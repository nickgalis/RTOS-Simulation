#include <gtest/gtest.h>
#include "rtos/Thread.h"
#include "rtos/Mutex.h"
#include "rtos/MessageQueue.h"
#include "sensors/Accelerometer.h"
#include "io/RegisterMap.h"
#include "io/IOHandler.h"
#include "control/PIDController.h"
#include <memory>
#include <atomic>
#include <thread>
#include <chrono>

class IntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        IO::initializeRegisters();
    }
    
    void TearDown() override {}
};

TEST_F(IntegrationTest, SensorIOHandlerIntegration) {
    auto accel = std::make_unique<Sensors::Accelerometer>();
    auto handler = std::make_unique<IO::IOHandler>(&IO::g_accelRegs, accel.get());
    
    accel->setGravity(0, 0, 9.81);
    handler->enableSensor();
    handler->acquireData();
    
    double data = handler->readData();
    EXPECT_NEAR(data, 9.81, 1.0);
}

TEST_F(IntegrationTest, ThreadMessageQueueCommunication) {
    RTOS::MessageQueue<int> queue;
    std::atomic<int> receivedSum(0);
    std::atomic<bool> running(true);
    
    auto producer = [&queue, &running]() {
        for (int i = 1; i <= 10 && running; ++i) {
            queue.send(i);
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    };
    
    auto consumer = [&queue, &receivedSum, &running]() {
        for (int i = 0; i < 10 && running; ++i) {
            auto msg = queue.receiveFor(std::chrono::milliseconds(100));
            if (msg) {
                receivedSum += *msg;
            }
        }
    };
    
    RTOS::Thread producerThread("Producer", producer, RTOS::ThreadPriority::NORMAL);
    RTOS::Thread consumerThread("Consumer", consumer, RTOS::ThreadPriority::NORMAL);
    
    producerThread.start();
    consumerThread.start();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    running = false;
    
    producerThread.join();
    consumerThread.join();
    
    EXPECT_EQ(receivedSum.load(), 55); // Sum of 1 to 10
}

TEST_F(IntegrationTest, MutexSensorThreadSafety) {
    auto accel = std::make_unique<Sensors::Accelerometer>();
    RTOS::Mutex mutex;
    std::atomic<bool> running(true);
    std::atomic<int> readCount(0);
    
    auto reader = [&accel, &mutex, &running, &readCount]() {
        while (running) {
            RTOS::MutexGuard lock(mutex);
            accel->read();
            readCount++;
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    };
    
    RTOS::Thread thread1("Reader1", reader, RTOS::ThreadPriority::NORMAL);
    RTOS::Thread thread2("Reader2", reader, RTOS::ThreadPriority::NORMAL);
    
    thread1.start();
    thread2.start();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    running = false;
    
    thread1.join();
    thread2.join();
    
    EXPECT_GT(readCount.load(), 0);
}

TEST_F(IntegrationTest, SensorControlLoop) {
    auto temp = std::make_unique<Sensors::Temperature>();
    auto handler = std::make_unique<IO::IOHandler>(&IO::g_tempRegs, temp.get());
    
    Control::PIDConfig config;
    config.kp = 2.0;
    config.ki = 0.5;
    config.kd = 0.1;
    config.setpoint = 30.0;
    config.outputMin = 0.0;
    config.outputMax = 50.0;
    
    Control::PIDController pid(config);
    
    temp->setAmbientTemperature(20.0);
    handler->enableSensor();
    
    // Run control loop
    for (int i = 0; i < 50; ++i) {
        handler->acquireData();
        double currentTemp = handler->readData();
        
        double output = pid.compute(currentTemp);
        temp->setHeatSource(output);
        
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    // Temperature should be moving toward setpoint
    handler->acquireData();
    double finalTemp = handler->readData();
    EXPECT_GT(finalTemp, 20.0); // Should be warmer than ambient
}

TEST_F(IntegrationTest, MultiSensorDataCollection) {
    auto accel = std::make_unique<Sensors::Accelerometer>();
    auto gyro = std::make_unique<Sensors::Gyroscope>();
    auto temp = std::make_unique<Sensors::Temperature>();
    
    auto accelHandler = std::make_unique<IO::IOHandler>(&IO::g_accelRegs, accel.get());
    auto gyroHandler = std::make_unique<IO::IOHandler>(&IO::g_gyroRegs, gyro.get());
    auto tempHandler = std::make_unique<IO::IOHandler>(&IO::g_tempRegs, temp.get());
    
    accelHandler->enableSensor();
    gyroHandler->enableSensor();
    tempHandler->enableSensor();
    
    accel->setGravity(0, 0, 9.81);
    gyro->setAngularVelocity(0.1, 0.0, 0.0);
    temp->setAmbientTemperature(25.0);
    
    struct SensorData {
        double accel;
        double gyro;
        double temp;
    };
    
    RTOS::MessageQueue<SensorData> dataQueue;
    RTOS::Mutex mutex;
    std::atomic<bool> running(true);
    
    auto collector = [&]() {
        while (running) {
            SensorData data;
            {
                RTOS::MutexGuard lock(mutex);
                accelHandler->acquireData();
                gyroHandler->acquireData();
                tempHandler->acquireData();
                
                data.accel = accelHandler->readData();
                data.gyro = gyroHandler->readData();
                data.temp = tempHandler->readData();
            }
            dataQueue.send(data);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    };
    
    RTOS::Thread collectorThread("Collector", collector, RTOS::ThreadPriority::HIGH);
    collectorThread.start();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    running = false;
    collectorThread.join();
    
    EXPECT_GT(dataQueue.size(), 0);
    
    auto data = dataQueue.tryReceive();
    ASSERT_TRUE(data.has_value());
    EXPECT_GT(data->accel, 0.0);
    EXPECT_GT(data->gyro, 0.0);
    EXPECT_GT(data->temp, 0.0);
}

TEST_F(IntegrationTest, FullSystemSimulation) {
    // Setup sensors
    auto accel = std::make_unique<Sensors::Accelerometer>();
    auto temp = std::make_unique<Sensors::Temperature>();
    
    auto accelHandler = std::make_unique<IO::IOHandler>(&IO::g_accelRegs, accel.get());
    auto tempHandler = std::make_unique<IO::IOHandler>(&IO::g_tempRegs, temp.get());
    
    accelHandler->enableSensor();
    tempHandler->enableSensor();
    
    accel->setGravity(0, 0, 9.81);
    temp->setAmbientTemperature(25.0);
    
    // Setup control
    Control::PIDConfig pidConfig;
    pidConfig.setpoint = 30.0;
    auto pid = std::make_unique<Control::PIDController>(pidConfig);
    
    // Shared resources
    RTOS::Mutex mutex;
    RTOS::MessageQueue<double> accelQueue;
    std::atomic<bool> running(true);
    std::atomic<int> cycles(0);
    
    // Sensor thread
    auto sensorTask = [&]() {
        while (running) {
            RTOS::MutexGuard lock(mutex);
            accelHandler->acquireData();
            double data = accelHandler->readData();
            accelQueue.send(data);
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    };
    
    // Control thread
    auto controlTask = [&]() {
        while (running) {
            RTOS::MutexGuard lock(mutex);
            tempHandler->acquireData();
            double currentTemp = tempHandler->readData();
            double output = pid->compute(currentTemp);
            temp->setHeatSource(output);
            cycles++;
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    };
    
    RTOS::Thread sensorThread("Sensor", sensorTask, RTOS::ThreadPriority::HIGH);
    RTOS::Thread controlThread("Control", controlTask, RTOS::ThreadPriority::HIGH);
    
    sensorThread.start();
    controlThread.start();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    running = false;
    
    sensorThread.join();
    controlThread.join();
    
    EXPECT_GT(cycles.load(), 0);
    EXPECT_GT(accelQueue.size(), 0);
}
