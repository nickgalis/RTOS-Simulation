cmake_minimum_required(VERSION 3.14)
project(RTOSSimulation VERSION 1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Source files (all in root directory)
set(ALL_SOURCES
    Accelerometer.cpp
    Gyroscope.cpp
    Temperature.cpp
    Pressure.cpp
    Sensor.cpp
    IOHandler.cpp
    RegisterMap.cpp
    PIDController.cpp
    Thread.cpp
    Scheduler.cpp
    Mutex.cpp
    Semaphore.cpp
)

# Main executable
add_executable(rtos_simulation 
    main.cpp
    ${ALL_SOURCES}
)

# Find threading library
find_package(Threads REQUIRED)
target_link_libraries(rtos_simulation PRIVATE Threads::Threads)

# Enable testing
# Note: Tests require Google Test which needs network access to download
# Uncomment to build tests if Google Test is available:
# enable_testing()
# add_subdirectory(tests)

# Installation
install(TARGETS rtos_simulation DESTINATION bin)
