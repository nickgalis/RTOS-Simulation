cmake_minimum_required(VERSION 3.14)

# Fetch Google Test
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        release-1.12.1
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Get all source files except main.cpp
file(GLOB_RECURSE TEST_SOURCES 
    "${CMAKE_SOURCE_DIR}/src/rtos/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/sensors/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/io/*.cpp"
    "${CMAKE_SOURCE_DIR}/src/control/*.cpp"
)
list(FILTER TEST_SOURCES EXCLUDE REGEX ".*main\\.cpp$")

# Create test executables
add_executable(test_rtos
    test_thread.cpp
    test_mutex.cpp
    test_semaphore.cpp
    test_message_queue.cpp
    ${TEST_SOURCES}
)

add_executable(test_sensors
    test_sensors.cpp
    ${TEST_SOURCES}
)

add_executable(test_io
    test_io.cpp
    ${TEST_SOURCES}
)

add_executable(test_control
    test_control.cpp
    ${TEST_SOURCES}
)

add_executable(test_integration
    test_integration.cpp
    ${TEST_SOURCES}
)

# Link with Google Test and threading library
target_link_libraries(test_rtos GTest::gtest_main Threads::Threads)
target_link_libraries(test_sensors GTest::gtest_main Threads::Threads)
target_link_libraries(test_io GTest::gtest_main Threads::Threads)
target_link_libraries(test_control GTest::gtest_main Threads::Threads)
target_link_libraries(test_integration GTest::gtest_main Threads::Threads)

# Include directories
target_include_directories(test_rtos PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_sensors PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_io PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_control PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(test_integration PRIVATE ${CMAKE_SOURCE_DIR}/include)

# Register tests with CTest
include(GoogleTest)
gtest_discover_tests(test_rtos)
gtest_discover_tests(test_sensors)
gtest_discover_tests(test_io)
gtest_discover_tests(test_control)
gtest_discover_tests(test_integration)
