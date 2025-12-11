#include "RegisterMap.h"
#include <cstring>

namespace IO {

// Define global register banks
SensorRegisters g_accelRegs;
SensorRegisters g_gyroRegs;
SensorRegisters g_tempRegs;
SensorRegisters g_pressureRegs;
DMARegisters g_dmaRegs;

void initializeRegisters() {
    // Zero out all registers
    std::memset((void*)&g_accelRegs, 0, sizeof(SensorRegisters));
    std::memset((void*)&g_gyroRegs, 0, sizeof(SensorRegisters));
    std::memset((void*)&g_tempRegs, 0, sizeof(SensorRegisters));
    std::memset((void*)&g_pressureRegs, 0, sizeof(SensorRegisters));
    std::memset((void*)&g_dmaRegs, 0, sizeof(DMARegisters));

    // Set default states
    g_accelRegs.status = SENSOR_STATUS_READY;
    g_gyroRegs.status = SENSOR_STATUS_READY;
    g_tempRegs.status = SENSOR_STATUS_READY;
    g_pressureRegs.status = SENSOR_STATUS_READY;

    // Set default sample rates
    g_accelRegs.sampleRate = static_cast<uint32_t>(SampleRate::HZ_1000);
    g_gyroRegs.sampleRate = static_cast<uint32_t>(SampleRate::HZ_1000);
    g_tempRegs.sampleRate = static_cast<uint32_t>(SampleRate::HZ_100);
    g_pressureRegs.sampleRate = static_cast<uint32_t>(SampleRate::HZ_100);
}

} // namespace IO
