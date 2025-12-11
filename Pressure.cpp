#include "Pressure.h"
#include <cmath>

namespace Sensors {

Pressure::Pressure(const std::string& name, double noiseLevel, double driftRate)
    : Sensor(name, noiseLevel, driftRate)
    , altitude_(0.0)
    , seaLevelPressure_(1013.25)  // Standard sea level pressure in hPa
    , currentPressure_(1013.25) {
}

SensorData Pressure::read() {
    if (!enabled_) {
        return SensorData(0.0, getTimestamp(), false);
    }

    sampleCount_++;

    // Barometric formula: P = P0 * exp(-Mgh/RT)
    // Simplified: P ≈ P0 * (1 - 0.0065h/288.15)^5.255
    const double tempLapseRate = 0.0065;  // K/m
    const double tempSeaLevel = 288.15;   // K
    const double exponent = 5.255;

    currentPressure_ = seaLevelPressure_ * 
                      std::pow(1.0 - (tempLapseRate * altitude_) / tempSeaLevel, exponent);

    double reading = addNoise(applyDrift(currentPressure_));

    return SensorData(reading, getTimestamp(), true);
}

void Pressure::setAltitude(double altitude) {
    altitude_ = altitude;
}

void Pressure::setSeaLevelPressure(double pressure) {
    seaLevelPressure_ = pressure;
}

} // namespace Sensors
