#ifndef IO_REGISTER_MAP_H
#define IO_REGISTER_MAP_H

#include <cstdint>
#include <atomic>

namespace IO {

// Memory-mapped register definitions (simulated)
// In real hardware, these would be actual memory addresses

// Sensor Control Register bit definitions
constexpr uint32_t SENSOR_CTRL_ENABLE     = 0x00000001;
constexpr uint32_t SENSOR_CTRL_CALIBRATE  = 0x00000002;
constexpr uint32_t SENSOR_CTRL_RESET      = 0x00000004;
constexpr uint32_t SENSOR_CTRL_INT_ENABLE = 0x00000008;

// Sensor Status Register bit definitions
constexpr uint32_t SENSOR_STATUS_READY    = 0x00000001;
constexpr uint32_t SENSOR_STATUS_ERROR    = 0x00000002;
constexpr uint32_t SENSOR_STATUS_OVERFLOW = 0x00000004;
constexpr uint32_t SENSOR_STATUS_VALID    = 0x00000008;

// Sample rate options (Hz)
enum class SampleRate : uint32_t {
    HZ_10 = 10,
    HZ_100 = 100,
    HZ_1000 = 1000,
    HZ_10000 = 10000
};

// Simulated hardware register structure
// Using volatile to prevent compiler optimizations
struct SensorRegisters {
    volatile uint32_t control;      // Control register
    volatile uint32_t status;       // Status register
    volatile uint32_t sampleRate;   // Sample rate configuration
    volatile uint32_t dataHigh;     // Upper 32 bits of data
    volatile uint32_t dataLow;      // Lower 32 bits of data
    volatile uint32_t interruptMask;// Interrupt mask
    volatile uint32_t errorCode;    // Error code register
    volatile uint32_t reserved;     // Reserved for future use
};

// DMA Control Register
struct DMARegisters {
    volatile uint32_t control;
    volatile uint32_t status;
    volatile uint32_t sourceAddr;
    volatile uint32_t destAddr;
    volatile uint32_t transferSize;
    volatile uint32_t reserved[3];
};

// Global simulated register banks
extern SensorRegisters g_accelRegs;
extern SensorRegisters g_gyroRegs;
extern SensorRegisters g_tempRegs;
extern SensorRegisters g_pressureRegs;
extern DMARegisters g_dmaRegs;

// Initialize all registers
void initializeRegisters();

} // namespace IO

#endif // IO_REGISTER_MAP_H
