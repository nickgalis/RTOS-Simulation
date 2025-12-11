#include "IOHandler.h"
#include <thread>
#include <cstring>

namespace IO {

IOHandler::IOHandler(SensorRegisters* regs, Sensors::Sensor* sensor)
    : registers_(regs)
    , sensor_(sensor) {
}

void IOHandler::writeControl(uint32_t value) {
    registers_->control = value;
    simulateHardwareDelay();
}

uint32_t IOHandler::readControl() const {
    uint32_t value = registers_->control;
    return value;
}

void IOHandler::writeStatus(uint32_t value) {
    registers_->status = value;
}

uint32_t IOHandler::readStatus() const {
    return registers_->status;
}

void IOHandler::writeSampleRate(uint32_t rate) {
    registers_->sampleRate = rate;
    simulateHardwareDelay();
}

uint32_t IOHandler::readSampleRate() const {
    return registers_->sampleRate;
}

void IOHandler::writeData(double value) {
    // Split double into two 32-bit registers
    uint64_t data;
    std::memcpy(&data, &value, sizeof(double));
    registers_->dataHigh = static_cast<uint32_t>(data >> 32);
    registers_->dataLow = static_cast<uint32_t>(data & 0xFFFFFFFF);
}

double IOHandler::readData() const {
    // Combine two 32-bit registers into double
    uint64_t data = (static_cast<uint64_t>(registers_->dataHigh) << 32) | 
                    registers_->dataLow;
    double value;
    std::memcpy(&value, &data, sizeof(double));
    return value;
}

void IOHandler::enableSensor() {
    writeControl(readControl() | SENSOR_CTRL_ENABLE);
    if (sensor_) {
        sensor_->enable();
    }
    setStatusBit(SENSOR_STATUS_READY);
}

void IOHandler::disableSensor() {
    writeControl(readControl() & ~SENSOR_CTRL_ENABLE);
    if (sensor_) {
        sensor_->disable();
    }
    clearStatusBit(SENSOR_STATUS_READY);
}

void IOHandler::calibrateSensor() {
    writeControl(readControl() | SENSOR_CTRL_CALIBRATE);
    if (sensor_) {
        sensor_->calibrate();
    }
    simulateHardwareDelay();
    writeControl(readControl() & ~SENSOR_CTRL_CALIBRATE);
}

void IOHandler::resetSensor() {
    writeControl(readControl() | SENSOR_CTRL_RESET);
    simulateHardwareDelay();
    writeControl(readControl() & ~SENSOR_CTRL_RESET);
    writeStatus(SENSOR_STATUS_READY);
}

bool IOHandler::isSensorEnabled() const {
    return (readControl() & SENSOR_CTRL_ENABLE) != 0;
}

bool IOHandler::isSensorReady() const {
    return getStatusBit(SENSOR_STATUS_READY);
}

bool IOHandler::hasError() const {
    return getStatusBit(SENSOR_STATUS_ERROR);
}

void IOHandler::acquireData() {
    if (!isSensorEnabled() || !sensor_) {
        setStatusBit(SENSOR_STATUS_ERROR);
        return;
    }

    clearStatusBit(SENSOR_STATUS_ERROR);
    
    // Read from sensor
    auto data = sensor_->read();
    
    if (data.valid) {
        writeData(data.value);
        setStatusBit(SENSOR_STATUS_VALID);
    } else {
        setStatusBit(SENSOR_STATUS_ERROR);
        clearStatusBit(SENSOR_STATUS_VALID);
    }
}

void IOHandler::configureSampleRate(SampleRate rate) {
    writeSampleRate(static_cast<uint32_t>(rate));
}

void IOHandler::simulateHardwareDelay() {
    // Simulate hardware register access delay (microseconds)
    std::this_thread::sleep_for(std::chrono::microseconds(5));
}

void IOHandler::setStatusBit(uint32_t bit) {
    writeStatus(readStatus() | bit);
}

void IOHandler::clearStatusBit(uint32_t bit) {
    writeStatus(readStatus() & ~bit);
}

bool IOHandler::getStatusBit(uint32_t bit) const {
    return (readStatus() & bit) != 0;
}

} // namespace IO
