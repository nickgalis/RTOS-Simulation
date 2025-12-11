#include <gtest/gtest.h>
#include "sensors/Accelerometer.h"
#include "sensors/Gyroscope.h"
#include "sensors/Temperature.h"
#include "sensors/Pressure.h"
#include <cmath>

class SensorTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(SensorTest, AccelerometerBasicRead) {
    Sensors::Accelerometer accel;
    
    auto data = accel.read();
    EXPECT_TRUE(data.valid);
    EXPECT_GT(data.timestamp, 0);
}

TEST_F(SensorTest, Accelerometer3DRead) {
    Sensors::Accelerometer accel;
    accel.setGravity(0, 0, 9.81);
    
    auto data = accel.read3D();
    EXPECT_TRUE(data.valid);
    EXPECT_NEAR(data.z, 9.81, 1.0); // Allow for noise
}

TEST_F(SensorTest, AccelerometerDisabled) {
    Sensors::Accelerometer accel;
    accel.disable();
    
    auto data = accel.read();
    EXPECT_FALSE(data.valid);
}

TEST_F(SensorTest, AccelerometerSampleCount) {
    Sensors::Accelerometer accel;
    
    EXPECT_EQ(accel.getSampleCount(), 0);
    accel.read();
    EXPECT_EQ(accel.getSampleCount(), 1);
    accel.read();
    EXPECT_EQ(accel.getSampleCount(), 2);
}

TEST_F(SensorTest, GyroscopeBasicRead) {
    Sensors::Gyroscope gyro;
    gyro.setAngularVelocity(1.0, 0.0, 0.0);
    
    auto data = gyro.read();
    EXPECT_TRUE(data.valid);
    EXPECT_NEAR(data.value, 1.0, 0.5);
}

TEST_F(SensorTest, Gyroscope3DRead) {
    Sensors::Gyroscope gyro;
    gyro.setAngularVelocity(1.0, 2.0, 3.0);
    
    auto data = gyro.read3D();
    EXPECT_TRUE(data.valid);
    EXPECT_NEAR(data.roll, 1.0, 0.5);
    EXPECT_NEAR(data.pitch, 2.0, 0.5);
    EXPECT_NEAR(data.yaw, 3.0, 0.5);
}

TEST_F(SensorTest, TemperatureBasicRead) {
    Sensors::Temperature temp;
    temp.setAmbientTemperature(25.0);
    
    auto data = temp.read();
    EXPECT_TRUE(data.valid);
    EXPECT_NEAR(data.value, 25.0, 5.0);
}

TEST_F(SensorTest, TemperatureHeatSource) {
    Sensors::Temperature temp;
    temp.setAmbientTemperature(20.0);
    temp.setHeatSource(10.0);
    
    // Take multiple readings to allow temperature to rise
    for (int i = 0; i < 100; ++i) {
        temp.read();
    }
    
    auto data = temp.read();
    EXPECT_GT(data.value, 20.0); // Should be warmer than ambient
}

TEST_F(SensorTest, PressureBasicRead) {
    Sensors::Pressure pressure;
    pressure.setSeaLevelPressure(1013.25);
    pressure.setAltitude(0.0);
    
    auto data = pressure.read();
    EXPECT_TRUE(data.valid);
    EXPECT_NEAR(data.value, 1013.25, 10.0);
}

TEST_F(SensorTest, PressureAltitudeEffect) {
    Sensors::Pressure pressure;
    pressure.setSeaLevelPressure(1013.25);
    
    pressure.setAltitude(0.0);
    auto seaLevel = pressure.read();
    
    pressure.setAltitude(1000.0);
    auto altitude = pressure.read();
    
    EXPECT_LT(altitude.value, seaLevel.value); // Higher altitude = lower pressure
}

TEST_F(SensorTest, SensorCalibration) {
    Sensors::Accelerometer accel;
    
    // Add some drift
    for (int i = 0; i < 100; ++i) {
        accel.read();
    }
    
    accel.calibrate();
    
    // After calibration, drift should be reset
    auto data = accel.read();
    EXPECT_TRUE(data.valid);
}

TEST_F(SensorTest, SensorEnableDisable) {
    Sensors::Accelerometer accel;
    
    EXPECT_TRUE(accel.isEnabled());
    
    accel.disable();
    EXPECT_FALSE(accel.isEnabled());
    
    accel.enable();
    EXPECT_TRUE(accel.isEnabled());
}
