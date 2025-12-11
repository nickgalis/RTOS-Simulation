#include "PIDController.h"
#include <algorithm>

namespace Control {

PIDController::PIDController(const PIDConfig& config)
    : config_(config)
    , integral_(0.0)
    , lastError_(0.0)
    , lastOutput_(0.0)
    , pTerm_(0.0)
    , iTerm_(0.0)
    , dTerm_(0.0)
    , firstRun_(true) {
}

double PIDController::compute(double input) {
    double dt = getTimeDelta();
    
    // Calculate error
    double error = config_.setpoint - input;
    
    // Proportional term
    pTerm_ = config_.kp * error;
    
    // Integral term with anti-windup
    integral_ += error * dt;
    // Clamp integral to prevent windup
    double maxIntegral = (config_.outputMax - config_.outputMin) / (2.0 * config_.ki);
    integral_ = clamp(integral_, -maxIntegral, maxIntegral);
    iTerm_ = config_.ki * integral_;
    
    // Derivative term
    double derivative = 0.0;
    if (!firstRun_) {
        derivative = (error - lastError_) / dt;
    }
    dTerm_ = config_.kd * derivative;
    
    // Calculate output
    double output = pTerm_ + iTerm_ + dTerm_;
    
    // Apply output limits
    output = clamp(output, config_.outputMin, config_.outputMax);
    
    // Store for next iteration
    lastError_ = error;
    lastOutput_ = output;
    firstRun_ = false;
    
    return output;
}

void PIDController::reset() {
    integral_ = 0.0;
    lastError_ = 0.0;
    lastOutput_ = 0.0;
    pTerm_ = 0.0;
    iTerm_ = 0.0;
    dTerm_ = 0.0;
    firstRun_ = true;
    lastTime_ = std::chrono::high_resolution_clock::now();
}

void PIDController::setSetpoint(double setpoint) {
    config_.setpoint = setpoint;
}

void PIDController::setGains(double kp, double ki, double kd) {
    config_.kp = kp;
    config_.ki = ki;
    config_.kd = kd;
}

void PIDController::setOutputLimits(double min, double max) {
    config_.outputMin = min;
    config_.outputMax = max;
}

double PIDController::clamp(double value, double min, double max) {
    return std::max(min, std::min(max, value));
}

double PIDController::getTimeDelta() {
    auto now = std::chrono::high_resolution_clock::now();
    
    if (firstRun_) {
        lastTime_ = now;
        return 0.001; // Return small dt for first run
    }
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(now - lastTime_);
    lastTime_ = now;
    
    // Convert to seconds
    return duration.count() / 1000000.0;
}

} // namespace Control
