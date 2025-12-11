#ifndef SENSORS_SENSOR_H
#define SENSORS_SENSOR_H

#include <string>
#include <random>
#include <atomic>

namespace Sensors {

struct SensorData {
    double value;
    uint64_t timestamp;
    bool valid;

    SensorData() : value(0.0), timestamp(0), valid(false) {}
    SensorData(double v, uint64_t t, bool val = true) 
        : value(v), timestamp(t), valid(val) {}
};

class Sensor {
public:
    Sensor(const std::string& name, double noiseLevel, double driftRate);
    virtual ~Sensor() = default;

    virtual SensorData read() = 0;
    virtual void calibrate();
    
    const std::string& getName() const { return name_; }
    bool isEnabled() const { return enabled_.load(); }
    void enable() { enabled_ = true; }
    void disable() { enabled_ = false; }
    
    uint64_t getSampleCount() const { return sampleCount_.load(); }

protected:
    double addNoise(double value);
    double applyDrift(double value);
    uint64_t getTimestamp() const;

    std::string name_;
    double noiseLevel_;
    double driftRate_;
    double driftAccumulator_;
    std::atomic<bool> enabled_;
    std::atomic<uint64_t> sampleCount_;
    
    std::mt19937 rng_;
    std::normal_distribution<double> noiseDist_;
};

} // namespace Sensors

#endif // SENSORS_SENSOR_H
