#include "Gyroscope.h"
#include <cmath>

namespace Sensors {

Gyroscope::Gyroscope(const std::string& name, double noiseLevel, double driftRate)
    : Sensor(name, noiseLevel, driftRate)
    , angularVelocityRoll_(0.0)
    , angularVelocityPitch_(0.0)
    , angularVelocityYaw_(0.0) {
}

SensorData Gyroscope::read() {
    if (!enabled_) {
        return SensorData(0.0, getTimestamp(), false);
    }

    sampleCount_++;

    // Calculate total angular velocity magnitude
    double magnitude = std::sqrt(
        angularVelocityRoll_ * angularVelocityRoll_ +
        angularVelocityPitch_ * angularVelocityPitch_ +
        angularVelocityYaw_ * angularVelocityYaw_
    );
    
    magnitude = addNoise(magnitude);
    magnitude = applyDrift(magnitude);

    return SensorData(magnitude, getTimestamp(), true);
}

GyroscopeData Gyroscope::read3D() {
    if (!enabled_) {
        return GyroscopeData(0, 0, 0, getTimestamp(), false);
    }

    sampleCount_++;

    double roll = addNoise(applyDrift(angularVelocityRoll_));
    double pitch = addNoise(applyDrift(angularVelocityPitch_));
    double yaw = addNoise(applyDrift(angularVelocityYaw_));

    return GyroscopeData(roll, pitch, yaw, getTimestamp(), true);
}

void Gyroscope::setAngularVelocity(double roll, double pitch, double yaw) {
    angularVelocityRoll_ = roll;
    angularVelocityPitch_ = pitch;
    angularVelocityYaw_ = yaw;
}

} // namespace Sensors
