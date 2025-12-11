#include "Accelerometer.h"
#include <cmath>

namespace Sensors {

Accelerometer::Accelerometer(const std::string& name, double noiseLevel, double driftRate)
    : Sensor(name, noiseLevel, driftRate)
    , gravityX_(0.0)
    , gravityY_(0.0)
    , gravityZ_(9.81)  // Default: gravity pointing down
    , accelX_(0.0)
    , accelY_(0.0)
    , accelZ_(0.0) {
}

SensorData Accelerometer::read() {
    if (!enabled_) {
        return SensorData(0.0, getTimestamp(), false);
    }

    sampleCount_++;

    // Calculate total acceleration magnitude
    double totalX = gravityX_ + accelX_;
    double totalY = gravityY_ + accelY_;
    double totalZ = gravityZ_ + accelZ_;
    
    double magnitude = std::sqrt(totalX * totalX + totalY * totalY + totalZ * totalZ);
    
    magnitude = addNoise(magnitude);
    magnitude = applyDrift(magnitude);

    return SensorData(magnitude, getTimestamp(), true);
}

AccelerometerData Accelerometer::read3D() {
    if (!enabled_) {
        return AccelerometerData(0, 0, 0, getTimestamp(), false);
    }

    sampleCount_++;

    double x = addNoise(applyDrift(gravityX_ + accelX_));
    double y = addNoise(applyDrift(gravityY_ + accelY_));
    double z = addNoise(applyDrift(gravityZ_ + accelZ_));

    return AccelerometerData(x, y, z, getTimestamp(), true);
}

void Accelerometer::setGravity(double gx, double gy, double gz) {
    gravityX_ = gx;
    gravityY_ = gy;
    gravityZ_ = gz;
}

void Accelerometer::setAcceleration(double ax, double ay, double az) {
    accelX_ = ax;
    accelY_ = ay;
    accelZ_ = az;
}

} // namespace Sensors
