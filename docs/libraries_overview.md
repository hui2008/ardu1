# ArduPilot Libraries Overview

This document describes every folder under `libraries/` in the ArduPilot codebase.

Libraries follow a naming convention:
- **`AP_`** — General ArduPilot shared libraries
- **`AC_`** — Copter-specific (and quadplane) control libraries
- **`AR_`** — Rover-specific libraries
- **`APM_`** — Legacy ArduPilotMega-era libraries

---

## Copter / Quadplane Control (`AC_*`)

| Folder | Description |
|---|---|
| **AC_AttitudeControl** | Attitude control system managing vehicle orientation using PID controllers for roll, pitch, and yaw stabilization. |
| **AC_AutoTune** | Automatic PID tuning using frequency response analysis to optimize multirotor control gains in flight. |
| **AC_Autorotation** | Helicopter autorotation controller managing entry, glide, and landing phases for safe emergency descents. |
| **AC_Avoidance** | Obstacle avoidance using Bendy Ruler and Dijkstra path-planning algorithms for dynamic route replanning. |
| **AC_CustomControl** | Custom control framework allowing user-defined attitude and motor control algorithms. |
| **AC_Fence** | Geofence library supporting altitude, circular, and polygon boundaries with multiple breach-action responses. |
| **AC_InputManager** | Pilot input management for handling manual control signals from radio receivers. |
| **AC_PID** | General-purpose PID controller with input filtering, derivative smoothing, integrator limiting, and slew rate control. |
| **AC_PrecLand** | Precision landing using visual targets (IRLock, MAVLink) and Kalman filtering for accurate landings. |
| **AC_Sprayer** | Crop sprayer control for managing pump speed and spinner based on vehicle velocity. |
| **AC_WPNav** | Waypoint navigation controller for autonomous missions including terrain following and rangefinder integration. |

---

## Fixed-Wing Control

| Folder | Description |
|---|---|
| **APM_Control** | Roll, pitch, yaw, and steer angle controllers for fixed-wing aircraft stabilization. |
| **AP_L1_Control** | L1 lateral control algorithm for path following with configurable damping. |
| **AP_Landing** | Fixed-wing landing system including flare, touchdown, and rollout control. |
| **AP_Navigation** | Generic navigation controller interface defining path-following algorithms. |
| **AP_Soaring** | Thermal soaring controller for autonomous ridge and thermal riding. |
| **AP_TECS** | Total Energy Control System coordinating throttle and pitch for speed/height management. |

---

## Rover Control (`AR_*`)

| Folder | Description |
|---|---|
| **AR_Motors** | Rover motor control system for differential drive and mecanum wheels. |
| **AR_WPNav** | Rover waypoint navigation for path following and turns. |

---

## State Estimation & Navigation

| Folder | Description |
|---|---|
| **AP_AHRS** | Attitude Heading Reference System frontend supporting multiple estimators (DCM, NavEKF2/3, external). |
| **AP_DAL** | Data Abstraction Layer for EKF estimators enabling log replay and offline tuning. |
| **AP_Declination** | Magnetic declination calculator using World Magnetic Model for heading correction. |
| **AP_InertialNav** | Velocity and position integrator wrapper around EKF state estimates. |
| **AP_NavEKF** | Extended Kalman Filter base definitions and common fusion equations. |
| **AP_NavEKF2** | 24-state EKF2 estimator with derivation-based approach (Paul Riseborough). |
| **AP_NavEKF3** | 24-state EKF3 estimator based on PX4 ECL derivations. |

---

## Sensors

| Folder | Description |
|---|---|
| **AP_AccelCal** | Accelerometer calibration using Gauss-Newton iterative optimization. |
| **AP_ADC** | Analog-to-digital converter support with ADS1115 I2C backend. |
| **AP_Airspeed** | Airspeed sensor driver supporting analog, digital, and external measurements. |
| **AP_Baro** | Barometric pressure sensor driver with altitude and pressure measurement. |
| **AP_Compass** | Magnetometer driver and compass calibration with motor interference compensation. |
| **AP_GPS** | GPS/GNSS receiver driver supporting multiple protocols and dual-antenna moving baseline. |
| **AP_GSOF** | Trimble GSOF protocol parser for decoding GNSS and INS data. |
| **AP_GyroFFT** | Gyroscope FFT analysis for detecting vibration frequencies and ESC noise. |
| **AP_InertialSensor** | IMU driver supporting gyro and accelerometer sensors. |
| **AP_OpticalFlow** | Optical flow sensor driver for velocity measurement without GPS. |
| **AP_RangeFinder** | Rangefinder driver supporting lidar, sonar, and infrared sensors. |
| **AP_RPM** | RPM measurement from PWM, pin, EFI, or harmonic notch feedback. |
| **AP_TemperatureSensor** | Temperature sensor driver supporting multiple temperature sensor types. |
| **AP_VisualOdom** | Visual odometry and external position estimation support. |
| **AP_WindVane** | Wind direction and speed measurement for sailboat and soaring aircraft. |
| **AP_WheelEncoder** | Wheel encoder odometry for ground distance and heading estimation. |

---

## Proximity & Avoidance

| Folder | Description |
|---|---|
| **AP_ADSB** | ADS-B receiver driver for tracking nearby manned aircraft and detecting collision threats. |
| **AP_AIS** | Automatic Identification System for receiving maritime vessel position and navigation data. |
| **AP_Avoidance** | ADSB-based situational awareness and automated collision avoidance maneuvering. |
| **AP_Beacon** | External positioning system interface supporting Pozyx, Marvelmind, and Nooploop localization. |
| **AP_IRLock** | IR lock sensor interface for automated target detection and tracking. |
| **AP_Proximity** | Proximity sensor driver for obstacle detection and collision avoidance. |
| **AP_SurfaceDistance** | Terrain height and distance calculation with glitch detection. |

---

## Motor & ESC

| Folder | Description |
|---|---|
| **AP_BLHeli** | ESC firmware update and configuration tool supporting MSP and BLHeli-4way protocols. |
| **AP_ESC_Telem** | ESC telemetry aggregation collecting RPM, current, voltage, and temperature data. |
| **AP_FETtecOneWire** | FETtec OneWire protocol driver for high-speed ESC communication and telemetry. |
| **AP_KDECAN** | KDE CAN protocol driver for motor and ESC control via CAN bus. |
| **AP_Motors** | Motor/rotor speed controller supporting multirotor and helicopter configurations. |
| **AP_PiccoloCAN** | Piccolo CAN protocol for ESC, servo, and ECU communication. |

---

## Communication & Telemetry

| Folder | Description |
|---|---|
| **AP_CRSF** | CRSF RC protocol support for high-bandwidth RC channel reception. |
| **AP_DDS** | Data Distribution Service (DDS) client for ROS2-compatible inter-process communication. |
| **AP_Devo_Telem** | Devo transmitter telemetry support for remote monitoring. |
| **AP_Frsky_Telem** | FrSky protocol telemetry for transmitting flight data to FrSky receivers. |
| **AP_Hott_Telem** | Hott telemetry transmitter support for Hott protocol RC receivers. |
| **AP_IBus_Telem** | FlySky i-BUS telemetry protocol for real-time data transmission. |
| **AP_LTM_Telem** | Lightweight telemetry (LTM) protocol support for transmitter data streaming. |
| **AP_MSP** | MSP protocol support for OSD, DJI transmitter, and telemetry systems. |
| **AP_NMEA_Output** | NMEA protocol output for GPS position and navigation data streaming. |
| **AP_Radio** | Direct radio interface for RFD900 and similar long-range modems. |
| **AP_RCProtocol** | Multi-protocol RC receiver decoder (PPM, SBUS, IBUS, DSM, CRSF). |
| **AP_RCTelemetry** | RC protocol telemetry for bidirectional data transmission. |
| **AP_RSSI** | Receiver signal strength indicator for radio link quality monitoring. |
| **AP_SBusOut** | S.Bus servo control output for external servo controllers. |
| **AP_Servo_Telem** | Servo telemetry feedback including position, current, and temperature. |
| **GCS_MAVLink** | MAVLink protocol implementation for ground control station communication. |

---

## Hardware Abstraction Layer (`AP_HAL*`)

| Folder | Description |
|---|---|
| **AP_HAL** | Hardware Abstraction Layer core interface defining hardware driver contracts. |
| **AP_HAL_ChibiOS** | HAL implementation for ARM Cortex STM32 boards running ChibiOS RTOS. |
| **AP_HAL_ESP32** | HAL implementation for Espressif ESP32 WiFi/Bluetooth SoC boards. |
| **AP_HAL_Empty** | Stub HAL implementation used as a skeleton for porting to new platforms. |
| **AP_HAL_Linux** | HAL implementation for Linux-based autopilot boards (Raspberry Pi, etc.). |
| **AP_HAL_QURT** | HAL implementation for Qualcomm QURT RTOS on Snapdragon platforms. |
| **AP_HAL_SITL** | HAL implementation for software-in-the-loop simulation on desktop computers. |

---

## Storage & Filesystem

| Folder | Description |
|---|---|
| **AP_Filesystem** | Filesystem abstraction layer supporting FATFS and LittleFS storage backends. |
| **AP_FlashIface** | Flash memory interface with JEDEC-standard command support for NOR flash devices. |
| **AP_FlashStorage** | Flash-based parameter storage using log-structured writes for wear leveling. |
| **AP_Logger** | Data logging system for recording flight telemetry to SD card. |
| **AP_Param** | Parameter storage, retrieval, and management system with EEPROM backing. |
| **AP_RAMTRON** | RAMTRON FRAM (ferroelectric RAM) driver for non-volatile parameter storage. |
| **AP_ROMFS** | Read-only embedded filesystem for firmware images and static data. |
| **StorageManager** | Non-volatile parameter storage area allocation and management. |

---

## Vehicle & System

| Folder | Description |
|---|---|
| **AP_Arming** | Vehicle arming/disarming with comprehensive pre-flight safety checks and logging. |
| **AP_AdvancedFailsafe** | Outback Challenge failsafe module for emergency mode selection during GPS/comms loss. |
| **AP_BoardConfig** | Board configuration managing hardware setup and feature enablement. |
| **AP_CheckFirmware** | Bootloader utility for verifying firmware integrity and board ID matching. |
| **AP_ExternalControl** | External control interface for MAVLink, DDS, and scripting command injection. |
| **AP_Follow** | Target-following system for maintaining proximity relative to another vehicle. |
| **AP_Mission** | Mission command execution supporting waypoints and conditional statements. |
| **AP_Module** | External module loading interface for hooking into the flight controller. |
| **AP_Scheduler** | Main task scheduler managing periodic function execution and timing. |
| **AP_SmartRTL** | Smart return-to-launch with recorded path pruning and optimization. |
| **AP_Stats** | Flight statistics collection including flight time, distance, and reboot counters. |
| **AP_Vehicle** | Vehicle base class and shared parameters for all autopilot types. |

---

## Peripherals & Payloads

| Folder | Description |
|---|---|
| **AP_Button** | GPIO button input handling with debouncing and event generation. |
| **AP_Camera** | Camera trigger and control supporting servo, relay, and MAVLink-based cameras. |
| **AP_DAC** | Digital-to-analog converter support for analog voltage output control. |
| **AP_EFI** | Electronic Fuel Injection support for combustion engine fuel and ignition management. |
| **AP_Generator** | Engine generator/alternator monitoring and fuel output control. |
| **AP_Gripper** | Servo-based gripper and payload release mechanism control. |
| **AP_ICEngine** | Internal combustion engine management for starter, ignition, and choke control. |
| **AP_LandingGear** | Landing gear retraction/deployment control with position feedback. |
| **AP_LeakDetector** | Water leak detection for submersible vehicle safety. |
| **AP_Mount** | Gimbal and camera mount control with servo and DroneCAN backends. |
| **AP_Notify** | Notification system for LED, buzzer, and display status indication. |
| **AP_ONVIF** | ONVIF IP camera protocol for pan-tilt-zoom control via network. |
| **AP_OSD** | On-screen display element rendering and positioning for video overlay. |
| **AP_OpenDroneID** | Remote ID/ADS-B transponder support for regulatory compliance. |
| **AP_Parachute** | Parachute deployment mechanism control via relay or servo. |
| **AP_Relay** | Relay output control for auxiliary equipment and payload triggers. |
| **AP_RobotisServo** | Robotis Dynamixel 2.0 protocol servo motor control. |
| **AP_SerialLED** | WS2812B addressable LED (Neopixel) control via serial protocol. |
| **AP_Torqeedo** | Torqeedo electric motor control via TQ Bus communication protocol. |
| **AP_VideoTX** | Video transmitter (VTX) control for FPV frequency and power adjustment. |
| **AP_Volz_Protocol** | Volz servo protocol for redundant servo control systems. |
| **AP_Winch** | Winch/tether control with speed and tension feedback. |

---

## Bus & Network

| Folder | Description |
|---|---|
| **AP_CANManager** | CAN bus interface manager for device communication and driver enumeration. |
| **AP_DroneCAN** | DroneCAN protocol implementation for CAN bus device communication and sensor integration. |
| **AP_IOMCU** | I/O microcontroller protocol handler for PX4IO PWM output expansion. |
| **AP_LightWareSerial** | LightWare laser rangefinder serial protocol driver. |
| **AP_Networking** | Network configuration and socket abstraction for IP communication. |
| **AP_SerialManager** | Serial port protocol assignment and baud rate configuration. |

---

## Utilities & Core

| Folder | Description |
|---|---|
| **AP_BattMonitor** | Battery monitoring for voltage, current, consumed energy, and cell-level monitoring. |
| **AP_Common** | Core library providing common definitions, utilities, and memory management helpers. |
| **AP_CSVReader** | CSV file parsing utility for reading comma-separated data. |
| **AP_CustomRotations** | Custom rotation matrix definitions for non-standard vehicle orientations. |
| **AP_InternalError** | Internal error tracking and diagnostic reporting for development and debugging. |
| **AP_JSON** | JSON parsing library for configuration file and data processing. |
| **AP_Math** | Mathematical utilities including vector/matrix operations and geometry functions. |
| **AP_Menu** | Simple command-line menu subsystem for interactive parameter tuning. |
| **AP_MultiHeap** | Multi-region heap memory management for STM32 boards with fragmented RAM. |
| **AP_OLC** | Open Location Code encoder for aircraft identification and tracking. |
| **AP_RTC** | Real-time clock synchronization and timezone offset management. |
| **AP_TempCalibration** | Sensor calibration based on temperature to improve accuracy. |
| **Filter** | Core filtering utilities including lowpass, average, derivative, and notch filters. |
| **PID** | Basic proportional-integral-derivative controller for generic control loops. |

---

## RC & Servo Channels

| Folder | Description |
|---|---|
| **AP_JSButton** | Joystick button mapping for controller-based vehicle control (ArduSub). |
| **AP_RCMapper** | RC input channel mapping for custom control stick configurations. |
| **AP_Quicktune** | Real-time PID tuning via RC transmitter stick adjustments. |
| **AP_ServoRelayEvents** | Mission-based servo and relay event handling and automation. |
| **AP_Tuning** | Transmitter-based parameter tuning via RC stick input channels. |
| **RC_Channel** | RC receiver input channel mapping and control signal scaling. |
| **SRV_Channel** | Servo output channel management with range scaling and trim offsets. |

---

## Scripting & Terrain

| Folder | Description |
|---|---|
| **AP_ExternalAHRS** | Serial interface for external AHRS systems (SBG, VectorNav, SensAItion). |
| **AP_Rally** | Rally point storage and nearest-point lookup for emergency land sites. |
| **AP_Scripting** | Lua scripting engine integration for vehicle customization. |
| **AP_Terrain** | Terrain database access and altitude-above-terrain calculations. |

---

## Simulation

| Folder | Description |
|---|---|
| **SITL** | Software-in-the-loop simulator with physics models for all vehicle types, enabling testing without hardware. |

---

## Documentation

| Folder | Description |
|---|---|
| **doc** | Library-level documentation and design notes. |

---

## Other

| Folder | Description |
|---|---|
| **COLCON_IGNORE** | Marker file telling colcon (ROS2 build tool) to skip this directory. |
