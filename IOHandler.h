#ifndef IO_IOHANDLER_H
#define IO_IOHANDLER_H

#include "RegisterMap.h"
#include "Sensor.h"
#include <memory>
#include <chrono>

namespace IO {

class IOHandler {
public:
    IOHandler(SensorRegisters* regs, Sensors::Sensor* sensor);
    ~IOHandler() = default;

    // Low-level register operations
    void writeControl(uint32_t value);
    uint32_t readControl() const;
    
    void writeStatus(uint32_t value);
    uint32_t readStatus() const;
    
    void writeSampleRate(uint32_t rate);
    uint32_t readSampleRate() const;
    
    void writeData(double value);
    double readData() const;
    
    // Hardware control operations
    void enableSensor();
    void disableSensor();
    void calibrateSensor();
    void resetSensor();
    
    bool isSensorEnabled() const;
    bool isSensorReady() const;
    bool hasError() const;
    
    // Data acquisition
    void acquireData();
    void configureSampleRate(SampleRate rate);

private:
    void simulateHardwareDelay();
    void setStatusBit(uint32_t bit);
    void clearStatusBit(uint32_t bit);
    bool getStatusBit(uint32_t bit) const;

    SensorRegisters* registers_;
    Sensors::Sensor* sensor_;
};

} // namespace IO

#endif // IO_IOHANDLER_H
