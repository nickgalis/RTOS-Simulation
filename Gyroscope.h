#ifndef SENSORS_GYROSCOPE_H
#define SENSORS_GYROSCOPE_H

#include "Sensor.h"

namespace Sensors {

struct GyroscopeData {
    double roll;   // Rotation around X-axis
    double pitch;  // Rotation around Y-axis
    double yaw;    // Rotation around Z-axis
    uint64_t timestamp;
    bool valid;

    GyroscopeData() : roll(0), pitch(0), yaw(0), timestamp(0), valid(false) {}
    GyroscopeData(double r, double p, double y, uint64_t t, bool v = true)
        : roll(r), pitch(p), yaw(y), timestamp(t), valid(v) {}
};

class Gyroscope : public Sensor {
public:
    Gyroscope(const std::string& name = "Gyroscope",
              double noiseLevel = 0.02,
              double driftRate = 0.00005);

    SensorData read() override;
    GyroscopeData read3D();

    void setAngularVelocity(double roll, double pitch, double yaw);

private:
    double angularVelocityRoll_;
    double angularVelocityPitch_;
    double angularVelocityYaw_;
};

} // namespace Sensors

#endif // SENSORS_GYROSCOPE_H
