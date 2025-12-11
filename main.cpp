#include "Scheduler.h"
#include "Thread.h"
#include "Mutex.h"
#include "Semaphore.h"
#include "MessageQueue.h"
#include "Accelerometer.h"
#include "Gyroscope.h"
#include "Temperature.h"
#include "Pressure.h"
#include "RegisterMap.h"
#include "IOHandler.h"
#include "PIDController.h"

#include <iostream>
#include <memory>
#include <iomanip>
#include <cmath>

// Shared data structures
struct SensorDataPacket {
    double accel;
    double gyro;
    double temp;
    double pressure;
    uint64_t timestamp;
};

// Global synchronization objects
RTOS::Mutex g_dataMutex;
RTOS::Mutex g_consoleMutex;  // Protect console output
RTOS::Semaphore g_dataSemaphore(0);
RTOS::MessageQueue<SensorDataPacket> g_dataQueue(50);

// Global sensors and handlers
std::unique_ptr<Sensors::Accelerometer> g_accel;
std::unique_ptr<Sensors::Gyroscope> g_gyro;
std::unique_ptr<Sensors::Temperature> g_temp;
std::unique_ptr<Sensors::Pressure> g_pressure;

std::unique_ptr<IO::IOHandler> g_accelHandler;
std::unique_ptr<IO::IOHandler> g_gyroHandler;
std::unique_ptr<IO::IOHandler> g_tempHandler;
std::unique_ptr<IO::IOHandler> g_pressureHandler;

std::unique_ptr<Control::PIDController> g_tempController;

std::atomic<bool> g_running(true);
std::atomic<int> g_cycleCount(0);

// Sensor reading thread (HIGH priority - 1kHz)
void sensorReadThread() {
    while (g_running) {
        SensorDataPacket packet;
        
        {
            RTOS::MutexGuard lock(g_dataMutex);
            
            // Acquire sensor data through I/O handlers
            g_accelHandler->acquireData();
            g_gyroHandler->acquireData();
            g_tempHandler->acquireData();
            g_pressureHandler->acquireData();
            
            // Read data from hardware registers
            packet.accel = g_accelHandler->readData();
            packet.gyro = g_gyroHandler->readData();
            packet.temp = g_tempHandler->readData();
            packet.pressure = g_pressureHandler->readData();
            packet.timestamp = std::chrono::high_resolution_clock::now()
                              .time_since_epoch().count();
        }
        
        // Send to processing thread
        g_dataQueue.send(packet);
        g_dataSemaphore.signal();
        
        std::this_thread::sleep_for(std::chrono::milliseconds(1)); // 1kHz
    }
}

// Data processing thread (NORMAL priority)
void dataProcessingThread() {
    while (g_running) {
        // Wait for data
        if (!g_dataSemaphore.waitFor(std::chrono::milliseconds(10))) {
            continue;
        }
        
        auto packetOpt = g_dataQueue.tryReceive();
        if (!packetOpt) {
            continue;
        }
        
        SensorDataPacket packet = *packetOpt;
        
        // Process data (simple filtering example)
        static double filteredAccel = 0.0;
        static double filteredGyro = 0.0;
        const double alpha = 0.1; // Low-pass filter coefficient
        
        filteredAccel = alpha * packet.accel + (1.0 - alpha) * filteredAccel;
        filteredGyro = alpha * packet.gyro + (1.0 - alpha) * filteredGyro;
        
        // Occasionally print processed data
        if (g_cycleCount % 100 == 0) {
            RTOS::MutexGuard consoleLock(g_consoleMutex);
            std::cout << std::fixed << std::setprecision(2)
                      << "Processed Data - Accel: " << filteredAccel 
                      << " m/s², Gyro: " << filteredGyro 
                      << " rad/s, Temp: " << packet.temp 
                      << " °C, Press: " << packet.pressure 
                      << " hPa" << std::endl;
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
}

// Control loop thread (HIGH priority)
void controlLoopThread() {
    const double targetTemp = 30.0; // Target temperature
    g_tempController->setSetpoint(targetTemp);
    
    while (g_running) {
        double currentTemp;
        
        {
            RTOS::MutexGuard lock(g_dataMutex);
            g_tempHandler->acquireData();
            currentTemp = g_tempHandler->readData();
        }
        
        // Compute control output
        double output = g_tempController->compute(currentTemp);
        
        // Apply control (in this case, adjust heat source)
        g_temp->setHeatSource(output);
        
        // Print control status occasionally
        if (g_cycleCount % 100 == 0) {
            RTOS::MutexGuard consoleLock(g_consoleMutex);
            std::cout << std::fixed << std::setprecision(2)
                      << "Control Loop - Target: " << targetTemp 
                      << " °C, Current: " << currentTemp 
                      << " °C, Output: " << output
                      << " (P: " << g_tempController->getProportionalTerm()
                      << ", I: " << g_tempController->getIntegralTerm()
                      << ", D: " << g_tempController->getDerivativeTerm()
                      << ")" << std::endl;
        }
        
        g_cycleCount++;
        std::this_thread::sleep_for(std::chrono::milliseconds(10)); // 100Hz
    }
}

// Monitoring thread (LOW priority)
void monitoringThread() {
    while (g_running) {
        std::this_thread::sleep_for(std::chrono::seconds(2));
        
        RTOS::MutexGuard consoleLock(g_consoleMutex);
        std::cout << "\n=== System Monitor ===" << std::endl;
        std::cout << "Cycles: " << g_cycleCount << std::endl;
        std::cout << "Queue size: " << g_dataQueue.size() << std::endl;
        std::cout << "Accel samples: " << g_accel->getSampleCount() << std::endl;
        std::cout << "Gyro samples: " << g_gyro->getSampleCount() << std::endl;
        std::cout << "Temp samples: " << g_temp->getSampleCount() << std::endl;
        std::cout << "Pressure samples: " << g_pressure->getSampleCount() << std::endl;
    }
}

int main() {
    std::cout << "=== RTOS Simulation Starting ===" << std::endl;
    std::cout << "Simulating VxWorks-style embedded system with sensor fusion" << std::endl;
    std::cout << std::endl;
    
    // Initialize hardware registers
    IO::initializeRegisters();
    
    // Create sensors
    g_accel = std::make_unique<Sensors::Accelerometer>();
    g_gyro = std::make_unique<Sensors::Gyroscope>();
    g_temp = std::make_unique<Sensors::Temperature>();
    g_pressure = std::make_unique<Sensors::Pressure>();
    
    // Set some initial sensor states
    g_accel->setAcceleration(0.0, 0.0, 2.0); // 2 m/s² upward acceleration
    g_gyro->setAngularVelocity(0.1, 0.0, 0.0); // 0.1 rad/s roll
    g_temp->setAmbientTemperature(25.0);
    g_pressure->setAltitude(100.0); // 100m altitude
    
    // Create I/O handlers
    g_accelHandler = std::make_unique<IO::IOHandler>(&IO::g_accelRegs, g_accel.get());
    g_gyroHandler = std::make_unique<IO::IOHandler>(&IO::g_gyroRegs, g_gyro.get());
    g_tempHandler = std::make_unique<IO::IOHandler>(&IO::g_tempRegs, g_temp.get());
    g_pressureHandler = std::make_unique<IO::IOHandler>(&IO::g_pressureRegs, g_pressure.get());
    
    // Enable all sensors through I/O handlers
    g_accelHandler->enableSensor();
    g_gyroHandler->enableSensor();
    g_tempHandler->enableSensor();
    g_pressureHandler->enableSensor();
    
    // Configure sample rates
    g_accelHandler->configureSampleRate(IO::SampleRate::HZ_1000);
    g_gyroHandler->configureSampleRate(IO::SampleRate::HZ_1000);
    g_tempHandler->configureSampleRate(IO::SampleRate::HZ_100);
    g_pressureHandler->configureSampleRate(IO::SampleRate::HZ_100);
    
    // Create PID controller for temperature control
    Control::PIDConfig pidConfig;
    pidConfig.kp = 2.0;
    pidConfig.ki = 0.5;
    pidConfig.kd = 0.1;
    pidConfig.setpoint = 30.0;
    pidConfig.outputMin = 0.0;
    pidConfig.outputMax = 50.0;
    g_tempController = std::make_unique<Control::PIDController>(pidConfig);
    
    // Create RTOS scheduler
    RTOS::Scheduler scheduler;
    
    // Add threads with different priorities
    scheduler.addThread(std::make_unique<RTOS::Thread>(
        "SensorRead", sensorReadThread, RTOS::ThreadPriority::HIGH));
    
    scheduler.addThread(std::make_unique<RTOS::Thread>(
        "DataProcessing", dataProcessingThread, RTOS::ThreadPriority::NORMAL));
    
    scheduler.addThread(std::make_unique<RTOS::Thread>(
        "ControlLoop", controlLoopThread, RTOS::ThreadPriority::HIGH));
    
    scheduler.addThread(std::make_unique<RTOS::Thread>(
        "Monitor", monitoringThread, RTOS::ThreadPriority::LOW));
    
    // Start the scheduler
    scheduler.start();
    
    std::cout << "\nRTOS Scheduler started with " << scheduler.getThreadCount() 
              << " threads" << std::endl;
    
    // Run for 10 seconds
    std::this_thread::sleep_for(std::chrono::seconds(10));
    
    // Print final status
    std::cout << "\n=== Final Status ===" << std::endl;
    scheduler.printStatus();
    
    // Stop the system
    g_running = false;
    scheduler.stop();
    
    std::cout << "\n=== RTOS Simulation Complete ===" << std::endl;
    std::cout << "Total cycles: " << g_cycleCount << std::endl;
    
    return 0;
}
