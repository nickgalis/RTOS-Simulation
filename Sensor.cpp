#include "Sensor.h"
#include <chrono>

namespace Sensors {

Sensor::Sensor(const std::string& name, double noiseLevel, double driftRate)
    : name_(name)
    , noiseLevel_(noiseLevel)
    , driftRate_(driftRate)
    , driftAccumulator_(0.0)
    , enabled_(true)
    , sampleCount_(0)
    , rng_(std::random_device{}())
    , noiseDist_(0.0, noiseLevel) {
}

void Sensor::calibrate() {
    driftAccumulator_ = 0.0;
}

double Sensor::addNoise(double value) {
    return value + noiseDist_(rng_);
}

double Sensor::applyDrift(double value) {
    driftAccumulator_ += driftRate_;
    return value + driftAccumulator_;
}

uint64_t Sensor::getTimestamp() const {
    auto now = std::chrono::high_resolution_clock::now();
    auto duration = now.time_since_epoch();
    return std::chrono::duration_cast<std::chrono::microseconds>(duration).count();
}

} // namespace Sensors
