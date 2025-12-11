# RTOS Simulation & Sensor Interface

A comprehensive C++ project simulating a VxWorks RTOS environment with hardware-in-the-loop sensor simulation, low-level I/O handling, and control loop logic.

## Project Overview

This project demonstrates embedded systems programming concepts including:
- **RTOS Thread Simulation**: Priority-based scheduling, thread synchronization
- **Sensor Simulation**: Multiple sensor types with realistic noise and drift
- **Low-Level I/O**: Memory-mapped register simulation
- **Control Systems**: PID controller implementation
- **Unit Testing**: Comprehensive test coverage with Google Test

## Architecture

```
┌─────────────────────────────────────────────────────────┐
│                   Application Layer                     │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐   │
│  │ Sensor Read  │  │   Data       │  │   Control    │   │
│  │   Thread     │→ │  Processing  │→ │     Loop     │   │
│  └──────────────┘  └──────────────┘  └──────────────┘   │
└─────────────────────────────────────────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────┐
│                    RTOS Layer                           │
│  ┌─────────┐  ┌────────┐  ┌─────────┐  ┌────────────┐   │
│  │ Thread  │  │ Mutex  │  │Semaphore│  │  Message   │   │
│  │Scheduler│  │        │  │         │  │   Queue    │   │
│  └─────────┘  └────────┘  └─────────┘  └────────────┘   │
└─────────────────────────────────────────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────┐
│                   I/O Handler Layer                     │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐      │
│  │  Register   │  │ I/O Handler │  │   Control   │      │
│  │    Map      │→ │   (MMIO)    │→ │     PID     │      │
│  └─────────────┘  └─────────────┘  └─────────────┘      │
└─────────────────────────────────────────────────────────┘
                           ↓
┌─────────────────────────────────────────────────────────┐
│                   Sensor Layer                          │
│  ┌──────────────┐  ┌──────────┐  ┌────────────┐         │
│  │Accelerometer │  │ Gyroscope│  │Temperature │ ...     │
│  └──────────────┘  └──────────┘  └────────────┘         │
└─────────────────────────────────────────────────────────┘
```

## Features

### RTOS Simulation
- **Thread Management**: Create, start, suspend, resume threads
- **Priority Scheduling**: Four priority levels (LOW, NORMAL, HIGH, CRITICAL)
- **Synchronization Primitives**:
  - Mutex with RAII guard
  - Semaphore with wait/signal operations
  - Message Queue for inter-thread communication
- **Thread States**: READY, RUNNING, BLOCKED, SUSPENDED, TERMINATED

### Sensor Simulation
- **Accelerometer**: 3-axis acceleration with configurable gravity
- **Gyroscope**: 3-axis angular velocity measurement
- **Temperature**: Thermal model with heat source simulation
- **Pressure**: Barometric pressure with altitude compensation
- **Realistic Effects**: Configurable noise, drift, and sampling rates

### Low-Level I/O (Memory-Mapped Registers)
- **Register Definitions**: Control, status, data, sample rate
- **Volatile Access**: Simulates hardware register behavior
- **I/O Operations**: Enable/disable, calibrate, reset, acquire data
- **Hardware Timing**: Simulated hardware access delays

### Control Systems
- **PID Controller**: Full PID implementation with anti-windup
- **Configurable Gains**: Proportional, integral, derivative tuning
- **Output Saturation**: Configurable min/max limits
- **Real-time Feedback**: Temperature control demonstration

## Directory Structure

```
rtos-simulation/
├── CMakeLists.txt           # Main build configuration
├── README.md                # This file
├── include/                 # Header files
│   ├── rtos/               # RTOS components
│   │   ├── Thread.h
│   │   ├── Scheduler.h
│   │   ├── Mutex.h
│   │   ├── Semaphore.h
│   │   └── MessageQueue.h
│   ├── sensors/            # Sensor definitions
│   │   ├── Sensor.h
│   │   ├── Accelerometer.h
│   │   ├── Gyroscope.h
│   │   ├── Temperature.h
│   │   └── Pressure.h
│   ├── io/                 # I/O handlers
│   │   ├── RegisterMap.h
│   │   └── IOHandler.h
│   └── control/            # Control systems
│       └── PIDController.h
├── src/                    # Implementation files
│   ├── rtos/
│   ├── sensors/
│   ├── io/
│   ├── control/
│   └── main.cpp            # Main application
└── tests/                  # Unit tests
    ├── CMakeLists.txt
    ├── test_thread.cpp
    ├── test_mutex.cpp
    ├── test_semaphore.cpp
    ├── test_message_queue.cpp
    ├── test_sensors.cpp
    ├── test_io.cpp
    ├── test_control.cpp
    └── test_integration.cpp
```

## Building the Project

### Prerequisites
- CMake 3.14 or higher
- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- pthread library (usually included on Linux/macOS)

### Build Instructions

```bash
# Clone or navigate to project directory
cd rtos-simulation

# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build
cmake --build .

# Run the main simulation
./rtos_simulation

# Run tests
ctest --verbose
# OR run individual test executables
./tests/test_rtos
./tests/test_sensors
./tests/test_io
./tests/test_control
./tests/test_integration
```

### Visual Studio (Windows)

```bash
# Generate Visual Studio solution
cmake -G "Visual Studio 17 2022" ..

# Open the generated .sln file
# Build from Visual Studio IDE
```

## Usage Examples

### Creating Threads

```cpp
#include "rtos/Thread.h"
#include "rtos/Scheduler.h"

RTOS::Scheduler scheduler;

auto task = []() {
    // Your task code here
};

scheduler.addThread(std::make_unique<RTOS::Thread>(
    "MyTask", task, RTOS::ThreadPriority::HIGH));

scheduler.start();
```

### Using Sensors with I/O Handlers

```cpp
#include "sensors/Accelerometer.h"
#include "io/RegisterMap.h"
#include "io/IOHandler.h"

IO::initializeRegisters();

auto accel = std::make_unique<Sensors::Accelerometer>();
auto handler = std::make_unique<IO::IOHandler>(&IO::g_accelRegs, accel.get());

handler->enableSensor();
handler->configureSampleRate(IO::SampleRate::HZ_1000);
handler->acquireData();

double data = handler->readData();
```

### PID Control Loop

```cpp
#include "control/PIDController.h"

Control::PIDConfig config;
config.kp = 2.0;
config.ki = 0.5;
config.kd = 0.1;
config.setpoint = 30.0;

Control::PIDController pid(config);

while (running) {
    double currentValue = sensor->read().value;
    double output = pid.compute(currentValue);
    actuator->apply(output);
}
```

### Thread Communication

```cpp
#include "rtos/MessageQueue.h"
#include "rtos/Mutex.h"

RTOS::MessageQueue<int> queue;
RTOS::Mutex mutex;

// Producer thread
auto producer = [&]() {
    for (int i = 0; i < 100; ++i) {
        queue.send(i);
    }
};

// Consumer thread
auto consumer = [&]() {
    while (true) {
        auto msg = queue.receive();
        if (msg) {
            process(*msg);
        }
    }
};
```

## Testing

The project includes comprehensive unit tests covering:

- **RTOS Components** (20+ tests)
  - Thread creation, execution, suspend/resume
  - Mutex locking and thread safety
  - Semaphore signaling and blocking
  - Message queue operations

- **Sensors** (15+ tests)
  - Data acquisition and validation
  - Noise and drift simulation
  - Enable/disable functionality
  - Multi-axis readings

- **I/O Handlers** (12+ tests)
  - Register read/write operations
  - Hardware control operations
  - Error handling
  - Sample rate configuration

- **Control Systems** (12+ tests)
  - PID computation
  - Gain tuning
  - Output saturation
  - Convergence behavior

- **Integration Tests** (7+ tests)
  - Multi-component interactions
  - Full system simulation
  - Thread safety with multiple components

### Running Specific Tests

```bash
# Run all tests
ctest

# Run with verbose output
ctest --verbose

# Run specific test suite
./tests/test_rtos
./tests/test_integration
```

## Performance Characteristics

- **Thread Overhead**: ~100 microseconds context switch simulation
- **Sensor Sample Rates**: 10Hz to 10kHz configurable
- **I/O Access Delay**: 5 microseconds simulated hardware delay
- **Control Loop**: Typically runs at 100Hz (10ms period)
- **Message Queue**: Lock-free operations with condition variables

## Technical Details

### Memory-Mapped I/O Simulation

The project simulates hardware registers using volatile structs:

```cpp
struct SensorRegisters {
    volatile uint32_t control;
    volatile uint32_t status;
    volatile uint32_t sampleRate;
    volatile uint32_t dataHigh;
    volatile uint32_t dataLow;
    volatile uint32_t interruptMask;
    volatile uint32_t errorCode;
    volatile uint32_t reserved;
};
```

### Thread Safety

All shared resources are protected using:
- RAII mutex guards for automatic lock management
- Atomic operations for flags and counters
- Message queues for safe inter-thread communication

### Realistic Sensor Simulation

Sensors include:
- Gaussian noise distribution
- Cumulative drift over time
- Calibration functionality
- Valid/invalid data flags

## Future Enhancements

Possible extensions to this project:
- [ ] DMA transfer simulation
- [ ] Interrupt handling
- [ ] Multi-core scheduling
- [ ] Real-time constraints (deadline scheduling)
- [ ] Network communication simulation
- [ ] More sensor types (magnetometer, GPS)
- [ ] Data logging and visualization
- [ ] Fault injection and recovery

## License

This project is provided as-is for educational and demonstration purposes.

## Author

Created as a demonstration of embedded systems programming concepts including RTOS simulation, hardware abstraction, and real-time control systems.

## References

- VxWorks RTOS documentation
- Memory-mapped I/O in embedded systems
- PID control theory
- Google Test framework
- C++17 threading and synchronization
