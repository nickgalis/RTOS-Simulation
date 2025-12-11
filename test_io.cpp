#include <gtest/gtest.h>
#include "io/RegisterMap.h"
#include "io/IOHandler.h"
#include "sensors/Accelerometer.h"

class IOHandlerTest : public ::testing::Test {
protected:
    void SetUp() override {
        IO::initializeRegisters();
        accel = std::make_unique<Sensors::Accelerometer>();
        handler = std::make_unique<IO::IOHandler>(&IO::g_accelRegs, accel.get());
    }
    
    void TearDown() override {
        handler.reset();
        accel.reset();
    }
    
    std::unique_ptr<Sensors::Accelerometer> accel;
    std::unique_ptr<IO::IOHandler> handler;
};

TEST_F(IOHandlerTest, RegisterInitialization) {
    EXPECT_EQ(IO::g_accelRegs.status, IO::SENSOR_STATUS_READY);
    EXPECT_EQ(IO::g_accelRegs.sampleRate, static_cast<uint32_t>(IO::SampleRate::HZ_1000));
}

TEST_F(IOHandlerTest, ControlRegisterWrite) {
    handler->writeControl(0x12345678);
    EXPECT_EQ(handler->readControl(), 0x12345678);
}

TEST_F(IOHandlerTest, StatusRegisterReadWrite) {
    handler->writeStatus(IO::SENSOR_STATUS_VALID);
    EXPECT_EQ(handler->readStatus(), IO::SENSOR_STATUS_VALID);
}

TEST_F(IOHandlerTest, DataRegisterReadWrite) {
    double testValue = 3.14159;
    handler->writeData(testValue);
    
    double readValue = handler->readData();
    EXPECT_DOUBLE_EQ(readValue, testValue);
}

TEST_F(IOHandlerTest, EnableDisableSensor) {
    handler->enableSensor();
    EXPECT_TRUE(handler->isSensorEnabled());
    EXPECT_TRUE(accel->isEnabled());
    
    handler->disableSensor();
    EXPECT_FALSE(handler->isSensorEnabled());
    EXPECT_FALSE(accel->isEnabled());
}

TEST_F(IOHandlerTest, SensorReadyStatus) {
    handler->enableSensor();
    EXPECT_TRUE(handler->isSensorReady());
    
    handler->disableSensor();
    EXPECT_FALSE(handler->isSensorReady());
}

TEST_F(IOHandlerTest, DataAcquisition) {
    handler->enableSensor();
    accel->setGravity(0, 0, 9.81);
    
    handler->acquireData();
    
    double data = handler->readData();
    EXPECT_NEAR(data, 9.81, 1.0); // Allow for noise
}

TEST_F(IOHandlerTest, SampleRateConfiguration) {
    handler->configureSampleRate(IO::SampleRate::HZ_10000);
    EXPECT_EQ(handler->readSampleRate(), static_cast<uint32_t>(IO::SampleRate::HZ_10000));
}

TEST_F(IOHandlerTest, CalibrateSensor) {
    handler->enableSensor();
    handler->calibrateSensor();
    
    // Sensor should still be enabled after calibration
    EXPECT_TRUE(handler->isSensorEnabled());
}

TEST_F(IOHandlerTest, ResetSensor) {
    handler->writeStatus(IO::SENSOR_STATUS_ERROR);
    handler->resetSensor();
    
    EXPECT_EQ(handler->readStatus(), IO::SENSOR_STATUS_READY);
}

TEST_F(IOHandlerTest, ErrorHandling) {
    handler->disableSensor();
    handler->acquireData(); // Try to acquire while disabled
    
    EXPECT_TRUE(handler->hasError());
}

TEST_F(IOHandlerTest, ControlBitManipulation) {
    handler->writeControl(0);
    handler->enableSensor();
    
    uint32_t control = handler->readControl();
    EXPECT_TRUE(control & IO::SENSOR_CTRL_ENABLE);
}
