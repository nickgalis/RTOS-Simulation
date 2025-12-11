#ifndef CONTROL_PID_CONTROLLER_H
#define CONTROL_PID_CONTROLLER_H

#include <cstdint>
#include <chrono>

namespace Control {

struct PIDConfig {
    double kp;           // Proportional gain
    double ki;           // Integral gain
    double kd;           // Derivative gain
    double setpoint;     // Target value
    double outputMin;    // Minimum output
    double outputMax;    // Maximum output

    PIDConfig() 
        : kp(1.0), ki(0.1), kd(0.05)
        , setpoint(0.0)
        , outputMin(-100.0), outputMax(100.0) {}
};

class PIDController {
public:
    explicit PIDController(const PIDConfig& config);
    ~PIDController() = default;

    double compute(double input);
    void reset();
    
    void setSetpoint(double setpoint);
    void setGains(double kp, double ki, double kd);
    void setOutputLimits(double min, double max);
    
    double getSetpoint() const { return config_.setpoint; }
    double getLastOutput() const { return lastOutput_; }
    double getLastError() const { return lastError_; }
    
    // Get individual terms for debugging
    double getProportionalTerm() const { return pTerm_; }
    double getIntegralTerm() const { return iTerm_; }
    double getDerivativeTerm() const { return dTerm_; }

private:
    double clamp(double value, double min, double max);
    double getTimeDelta();

    PIDConfig config_;
    double integral_;
    double lastError_;
    double lastOutput_;
    
    // Individual terms for inspection
    double pTerm_;
    double iTerm_;
    double dTerm_;
    
    std::chrono::high_resolution_clock::time_point lastTime_;
    bool firstRun_;
};

} // namespace Control

#endif // CONTROL_PID_CONTROLLER_H
