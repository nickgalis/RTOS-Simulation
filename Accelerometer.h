#ifndef SENSORS_ACCELEROMETER_H
#define SENSORS_ACCELEROMETER_H

#include "Sensor.h"

namespace Sensors {

struct AccelerometerData {
    double x;
    double y;
    double z;
    uint64_t timestamp;
    bool valid;

    AccelerometerData() : x(0), y(0), z(0), timestamp(0), valid(false) {}
    AccelerometerData(double x_, double y_, double z_, uint64_t t, bool v = true)
        : x(x_), y(y_), z(z_), timestamp(t), valid(v) {}
};

class Accelerometer : public Sensor {
public:
    Accelerometer(const std::string& name = "Accelerometer", 
                  double noiseLevel = 0.05,
                  double driftRate = 0.0001);

    SensorData read() override;
    AccelerometerData read3D();

    void setGravity(double gx, double gy, double gz);
    void setAcceleration(double ax, double ay, double az);

private:
    double gravityX_;
    double gravityY_;
    double gravityZ_;
    double accelX_;
    double accelY_;
    double accelZ_;
};

} // namespace Sensors

#endif // SENSORS_ACCELEROMETER_H
