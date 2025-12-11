#ifndef SENSORS_PRESSURE_H
#define SENSORS_PRESSURE_H

#include "Sensor.h"

namespace Sensors {

class Pressure : public Sensor {
public:
    Pressure(const std::string& name = "Pressure",
             double noiseLevel = 0.1,
             double driftRate = 0.0002);

    SensorData read() override;

    void setAltitude(double altitude);
    void setSeaLevelPressure(double pressure);
    double getPressure() const { return currentPressure_; }

private:
    double altitude_;           // meters
    double seaLevelPressure_;   // hPa
    double currentPressure_;    // hPa
};

} // namespace Sensors

#endif // SENSORS_PRESSURE_H
