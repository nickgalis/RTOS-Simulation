#include "Temperature.h"

namespace Sensors {

Temperature::Temperature(const std::string& name, double noiseLevel, double driftRate)
    : Sensor(name, noiseLevel, driftRate)
    , ambientTemperature_(25.0)  // 25°C ambient
    , currentTemperature_(25.0)
    , heatRate_(0.0)
    , coolingRate_(0.1) {
}

SensorData Temperature::read() {
    if (!enabled_) {
        return SensorData(0.0, getTimestamp(), false);
    }

    sampleCount_++;

    // Simple thermal model: approach ambient + heat source
    double targetTemp = ambientTemperature_ + heatRate_;
    double tempDiff = targetTemp - currentTemperature_;
    currentTemperature_ += tempDiff * coolingRate_;

    double reading = addNoise(applyDrift(currentTemperature_));

    return SensorData(reading, getTimestamp(), true);
}

void Temperature::setAmbientTemperature(double temp) {
    ambientTemperature_ = temp;
}

void Temperature::setHeatSource(double heatRate) {
    heatRate_ = heatRate;
}

} // namespace Sensors
