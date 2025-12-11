#ifndef SENSORS_TEMPERATURE_H
#define SENSORS_TEMPERATURE_H

#include "Sensor.h"

namespace Sensors {

class Temperature : public Sensor {
public:
    Temperature(const std::string& name = "Temperature",
                double noiseLevel = 0.5,
                double driftRate = 0.001);

    SensorData read() override;

    void setAmbientTemperature(double temp);
    void setHeatSource(double heatRate);
    double getTemperature() const { return currentTemperature_; }

private:
    double ambientTemperature_;
    double currentTemperature_;
    double heatRate_;
    double coolingRate_;
};

} // namespace Sensors

#endif // SENSORS_TEMPERATURE_H
