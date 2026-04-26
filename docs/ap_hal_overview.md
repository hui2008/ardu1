# AP_HAL — Hardware Abstraction Layer

The `AP_HAL` library defines the core hardware abstraction interfaces for ArduPilot. Every platform-specific HAL implementation (`AP_HAL_ChibiOS`, `AP_HAL_Linux`, `AP_HAL_SITL`, etc.) implements these pure virtual interfaces, allowing the rest of ArduPilot to be hardware-agnostic.

---

## Root Files

| File | Description |
|---|---|
| **AP_HAL.h** | Master include that aggregates all major HAL module interfaces (UARTDriver, Storage, GPIO, RCInput, RCOutput, Scheduler, etc.) into a single compilation unit. |
| **AP_HAL_Boards.h** | Preprocessor enumeration defining all supported board types (SITL, Linux, ChibiOS, ESP32, QURT, Empty) and their subtypes with compile-time configuration. |
| **AP_HAL_Macros.h** | Platform-specific macros that prevent unintended use of double-precision math functions and control floating-point behavior across hardware platforms. |
| **AP_HAL_Main.h** | Defines the `AP_HAL_MAIN()` macro that provides the standard entry point and main loop infrastructure for HAL-based applications. |
| **AP_HAL_Namespace.h** | Forward declarations of all major AP_HAL classes and type definitions, organizing them within the `AP_HAL` namespace. |
| **HAL.h** | Core `HAL` class definition that aggregates all peripheral drivers (UART, I2C, SPI, GPIO, etc.) and provides the main hardware abstraction interface. |
| **HAL.cpp** | Implementation of HAL callback constructor for setup/loop function storage. |
| **system.h** | Interface for timing functions (`millis()`, `micros()`) and timeout helper templates with robust wraparound handling. |
| **system.cpp** | Implementation of 16-bit microsecond and millisecond timing wrappers. |
| **ap_setjmp.h** | Platform-specific setjmp/longjmp wrapper using ARM-optimized implementations for floating-point register saving on Cortex platforms. |
| **LogStructure.h** | Macro definitions for UART statistics logging structure and formatting for the data logger. |

---

## Peripheral Interfaces (Pure Virtual)

These headers define the abstract interfaces that each HAL backend must implement.

| File | Description |
|---|---|
| **AnalogIn.h** | Interface for analog input channels and the `AnalogIn` class for reading ADC values, board voltage, and servo rail voltage. |
| **CANIface.h** | Interface for CAN frame structure and `CANIface` class for transmitting/receiving CAN messages (standard, extended, RTR, error frames). |
| **CANIface.cpp** | CAN frame priority comparison logic and helper methods. |
| **Device.h** | Abstract base class for hardware devices defining common functionality for I2C, SPI, and other buses with register checking and device access patterns. |
| **Device.cpp** | Register checking functionality for sensor validation and device health monitoring during flight. |
| **DSP.h** | Interface for DSP operations including FFT analysis and frequency peak detection for sensor signal processing. |
| **DSP.cpp** | FFT-based digital signal processing implementation including frequency analysis, peak detection, and Hanning window support. |
| **Flash.h** | Interface for flash memory operations including page management, erasing, and writing firmware/configuration data. |
| **GPIO.h** | Interface for digital GPIO operations including PWM source tracking and digital I/O pin control. |
| **GPIO.cpp** | `PWMSource` class implementation for interrupt-based PWM input detection for RC receiver signals. |
| **I2CDevice.h** | Interface for I2C communication including transfer modes, register operations, and semaphore management. |
| **OpticalFlow.h** | Interface for optical flow sensors providing pixel flow integration, gyro integration, and quality metrics. |
| **RCInput.h** | Interface for RC receiver input handling including signal reading, RSSI, and protocol detection. |
| **RCOutput.h** | Interface for PWM/DShot output control with support for multiple ESC protocols and output modes. |
| **RCOutput.cpp** | Helper for converting RC output modes to string descriptions and banner formatting. |
| **Scheduler.h** | Interface for task scheduling, timing operations, and thread priority management. |
| **Scheduler.cpp** | Scheduler callback registration and delay handling utilities. |
| **Semaphores.h** | Interface for binary and recursive semaphores with blocking and non-blocking acquisition. |
| **Semaphores.cpp** | Semaphore locking utilities and the `WithSemaphore` RAII wrapper class. |
| **SPIDevice.h** | Interface for SPI communication including transfer modes, bus speed control, and register operations. |
| **Storage.h** | Interface for persistent storage operations — read/write blocks and erase. |
| **Storage.cpp** | Default implementation of storage erase using block writes. |
| **UARTDriver.h** | Interface for serial communication including baud rate configuration, locking, and flow control. |
| **UARTDriver.cpp** | Generic UART functionality including port locking and locked read/write operations. |
| **Util.h** | Interface for utility functions — snprintf, watchdog status, filesystem paths, and soft arming state. |
| **Util.cpp** | String formatting utilities and buffer printer helper for vsnprintf operations. |
| **WSPIDevice.h** | Interface for wide SPI (WSPI/QSPI) operations with configuration constants for command/address/data line modes. |

---

## Simulation

| File | Description |
|---|---|
| **SIMState.h** | Simulation state interface including SITL vehicle models, sensor simulations, and environmental parameters. |
| **SIMState.cpp** | Simulation state management for SITL including vehicle physics models and sensor simulations. |

---

## Board Configuration (`board/`)

Per-platform compile-time configuration headers defining memory sizes, feature flags, and storage paths.

| File | Description |
|---|---|
| **chibios.h** | ChibiOS board config — memory class, program size limits, and feature availability macros. |
| **empty.h** | Minimal stub config for the empty/dummy HAL implementation. |
| **esp32.h** | ESP32 config — directory paths, memory class, and HAL semaphore definitions. |
| **linux.h** | Linux config — storage paths, CPU class, and optional optical flow sensor addresses. |
| **qurt.h** | QURT/Qualcomm hexagon DSP config with minimal features. |
| **sitl.h** | SITL simulation config with configurable flash emulation types and directory paths. |

---

## Utility Library (`utility/`)

Shared utilities used across HAL backends.

### Stream & I/O

| File | Description |
|---|---|
| **BetterStream.h / .cpp** | Abstract stream class providing `printf`/`vprintf` formatted output and convenience methods for character/string I/O. |
| **print_vprintf.h / .cpp** | Core formatted output engine implementing vprintf functionality with float, integer, and string support. |
| **RingBuffer.h / .cpp** | Circular buffer template for efficient producer-consumer patterns with atomic operations. |
| **DataRateLimit.h / .cpp** | Calculator for maximum bytes transmittable within a time interval given a rate limit. |
| **packetise.h / .cpp** | MAVLink packet boundary detection for optimized transmission over serial links. |

### Networking

| File | Description |
|---|---|
| **Socket.h** | Socket class header providing wrapper interface for socket operations. |
| **Socket.hpp** | Template socket implementation for connection, binding, and datagram operations (UDP/TCP). |
| **Socket.cpp** | Cross-platform socket implementation supporting both BSD and lwIP sockets. |
| **Socket_native.h / .cpp** | Native socket support selector for SITL and Linux platforms using system sockets. |

### RC Protocol Decoders

| File | Description |
|---|---|
| **dsm.h / .cpp** | Spektrum DSM RC protocol decoder supporting 10-bit and 11-bit channel resolution. |
| **srxl.h / .cpp** | SRXL protocol decoder for Spektrum AR7700 and Multiplex SRXL receivers (v1, v2, v5 variants). |
| **st24.h / .cpp** | Yuneec ST24 transmitter RC protocol decoder. |
| **sumd.h / .cpp** | Graupner HoTT SUMD/SUMH protocol decoder. |

### Motor Output

| File | Description |
|---|---|
| **RCOutput_Tap.h / .cpp** | TAP UART ESC protocol implementation for motor communication (based on PX4 firmware). |
| **RCOutput_Tap_Linux.cpp** | Linux-specific TAP UART ESC serial port configuration using custom termios settings. |

### Helpers

| File | Description |
|---|---|
| **OwnPtr.h** | Smart pointer with RAII ownership semantics and move semantics for automatic memory management. |
| **functor.h** | Type-safe callback bindings for member functions using template-based functors. |
| **getopt_cpp.h / .cpp** | C++ wrapper for `getopt_long` command-line argument parsing with long option support. |
| **ftoa_engine.h / .cpp** | Floating-point to ASCII conversion engine with precision and decimal control. |
| **utoa_invert.cpp** | Unsigned integer to ASCII conversion in octal, decimal, and hexadecimal. |
| **xtoa_fast.h** | Fast integer-to-string conversion helper with prefix and case control. |
| **replace.h / .cpp** | `memrchr` replacement for platforms that lack it. |
| **sparse-endian.h** | Endianness conversion utilities with bitwise type annotations for static analysis. |

---

## Tests (`tests/`)

| File | Description |
|---|---|
| **test_prescaler.cpp** | Unit tests for RCOutput bitrate prescaler calculation for DShot and other motor protocols. |
| **test_timeouts.cpp** | Unit tests for `timeout_expired` and `timeout_remaining` template functions with wraparound handling. |
| **test_vsnprintf.cpp** | Unit tests for `snprintf`/`vsnprintf` string formatting with truncation and float conversion. |
| **wscript** | Waf build configuration for compiling the AP_HAL tests. |

---

## Examples (`examples/`)

Standalone example programs demonstrating individual HAL features.

| Directory | Purpose |
|---|---|
| **AnalogIn/** | Demonstrates analog input reading. |
| **BinarySem/** | Demonstrates binary semaphore usage. |
| **DSP_test/** | Demonstrates DSP / FFT functionality. |
| **Printf/** | Demonstrates formatted output via HAL. |
| **RCInput/** | Demonstrates RC receiver input reading. |
| **RCInputToRCOutput/** | Demonstrates passthrough from RC input to output. |
| **RCOutput/** | Demonstrates PWM/DShot servo output. |
| **RCOutput2/** | Extended RC output demonstration. |
| **RNG_test/** | Demonstrates random number generation. |
| **RingBuffer/** | Demonstrates ring buffer operations. |
| **Storage/** | Demonstrates persistent storage read/write. |
| **UART_chargen/** | UART character generation stress test. |
| **UART_test/** | Demonstrates UART serial communication. |
