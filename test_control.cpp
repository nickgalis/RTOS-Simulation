#include <gtest/gtest.h>
#include "control/PIDController.h"
#include <thread>
#include <chrono>
#include <cmath>

class PIDControllerTest : public ::testing::Test {
protected:
    void SetUp() override {
        config.kp = 1.0;
        config.ki = 0.1;
        config.kd = 0.05;
        config.setpoint = 100.0;
        config.outputMin = -50.0;
        config.outputMax = 50.0;
    }
    
    Control::PIDConfig config;
};

TEST_F(PIDControllerTest, Initialization) {
    Control::PIDController pid(config);
    
    EXPECT_DOUBLE_EQ(pid.getSetpoint(), 100.0);
    EXPECT_DOUBLE_EQ(pid.getLastOutput(), 0.0);
}

TEST_F(PIDControllerTest, ProportionalTerm) {
    config.ki = 0.0;
    config.kd = 0.0;
    Control::PIDController pid(config);
    
    double input = 90.0; // Error = 10.0
    double output = pid.compute(input);
    
    // P-only: output = kp * error = 1.0 * 10.0 = 10.0
    EXPECT_NEAR(output, 10.0, 0.1);
}

TEST_F(PIDControllerTest, OutputLimits) {
    config.kp = 100.0; // Large gain to exceed limits
    Control::PIDController pid(config);
    
    double input = 0.0; // Large error
    double output = pid.compute(input);
    
    EXPECT_LE(output, config.outputMax);
    EXPECT_GE(output, config.outputMin);
}

TEST_F(PIDControllerTest, IntegralAccumulation) {
    config.kp = 0.0;
    config.kd = 0.0;
    config.ki = 0.1;
    Control::PIDController pid(config);
    
    // Apply constant error multiple times
    for (int i = 0; i < 10; ++i) {
        pid.compute(90.0); // Constant error of 10
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    // Integral should accumulate
    double integralTerm = pid.getIntegralTerm();
    EXPECT_GT(std::abs(integralTerm), 0.0);
}

TEST_F(PIDControllerTest, DerivativeTerm) {
    config.kp = 0.0;
    config.ki = 0.0;
    config.kd = 1.0;
    Control::PIDController pid(config);
    
    pid.compute(100.0); // Error = 0
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    
    pid.compute(90.0); // Error jumps to 10
    
    // Derivative should be non-zero due to error change
    double derivativeTerm = pid.getDerivativeTerm();
    EXPECT_NE(derivativeTerm, 0.0);
}

TEST_F(PIDControllerTest, SetpointChange) {
    Control::PIDController pid(config);
    
    EXPECT_DOUBLE_EQ(pid.getSetpoint(), 100.0);
    
    pid.setSetpoint(200.0);
    EXPECT_DOUBLE_EQ(pid.getSetpoint(), 200.0);
}

TEST_F(PIDControllerTest, GainChange) {
    Control::PIDController pid(config);
    
    pid.setGains(2.0, 0.2, 0.1);
    
    double input = 90.0;
    double output = pid.compute(input);
    
    // With kp=2.0, error=10, P-term should be 20
    EXPECT_NEAR(pid.getProportionalTerm(), 20.0, 0.1);
}

TEST_F(PIDControllerTest, Reset) {
    Control::PIDController pid(config);
    
    // Run controller to build up state
    for (int i = 0; i < 10; ++i) {
        pid.compute(90.0);
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    EXPECT_NE(pid.getIntegralTerm(), 0.0);
    
    pid.reset();
    
    // After reset, integral should be zero
    double output = pid.compute(90.0);
    EXPECT_NEAR(pid.getIntegralTerm(), 0.0, 0.1);
}

TEST_F(PIDControllerTest, ConvergenceToSetpoint) {
    config.kp = 1.0;
    config.ki = 0.5;
    config.kd = 0.1;
    Control::PIDController pid(config);
    
    double plant = 0.0; // Simulated system state
    
    // Run control loop
    for (int i = 0; i < 100; ++i) {
        double output = pid.compute(plant);
        plant += output * 0.1; // Simple integrator plant model
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    // Should converge close to setpoint
    EXPECT_NEAR(plant, config.setpoint, 5.0);
}

TEST_F(PIDControllerTest, ZeroError) {
    Control::PIDController pid(config);
    
    double output = pid.compute(100.0); // Input = setpoint
    
    EXPECT_NEAR(output, 0.0, 0.1);
    EXPECT_NEAR(pid.getLastError(), 0.0, 0.1);
}

TEST_F(PIDControllerTest, IndividualTerms) {
    Control::PIDController pid(config);
    
    pid.compute(90.0);
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    pid.compute(85.0);
    
    double pTerm = pid.getProportionalTerm();
    double iTerm = pid.getIntegralTerm();
    double dTerm = pid.getDerivativeTerm();
    
    // All terms should contribute
    EXPECT_NE(pTerm, 0.0);
    EXPECT_NE(iTerm, 0.0);
    EXPECT_NE(dTerm, 0.0);
}
