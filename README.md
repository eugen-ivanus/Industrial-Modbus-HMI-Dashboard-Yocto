
# Lightweight Industrial Modbus HMI – Performance Analytics Dashboard – Yocto Operating System

A custom embedded Linux operating system built with the Yocto Project for Raspberry Pi 4, featuring a C++ / Qt 6 HMI application for monitoring two Modbus RTU buses and a Modbus TCP endpoint, managing connection lifecycles, and calculating on-demand performance analytics.

## Display Requirements

Connect a monitor directly to the Raspberry Pi 4 via HDMI to access and operate the graphical HMI interface.

## Overview

This Yocto-based HMI operating system boots directly into a graphical environment running the Qt 6 application.

The interface provides a main control window alongside dedicated secondary dialogs for RTU and TCP devices. Operators can open device connection windows, establish and terminate RTU/TCP sessions, monitor the local HMI network status, and refresh a monospace analytics dashboard covering RTU1, RTU2, and TCP.

## Hardware & Modbus Configuration

**Target Platform:** Raspberry Pi 4 running a custom Yocto-based Linux image with HDMI display support for the Qt 6 graphical interface.

**Modbus RTU Bus 1 (`modbusRTU_1`):**
- Device: `/dev/ttyUSB0`
- Baud rate: 9600
- Parity: None (N)
- Data bits: 8
- Stop bits: 1

**Modbus RTU Bus 2 (`modbusRTU_2`):**
- Device: `/dev/ttyUSB1`
- Baud rate: 115200
- Parity: Even (E)
- Data bits: 8
- Stop bits: 1

**Modbus TCP (`modbusTCP`):**
- PLC IP address: `192.168.1.100`
- Port: `502`

## Features

### Connection Management

Dedicated controls for opening RTU and TCP device windows and managing communication sessions:

- Establish RTU Connection / Close RTU Connection
- Establish TCP Connection / Close TCP Connection

### Modbus RTU Monitoring

Side-by-side monitoring panels for Modbus RTU Device 1 and Modbus RTU Device 2, displaying:

- RPM
- Setpoint
- Temperature
- Pressure
- Voltage
- Current
- Frequency
- Power
- Status
- Alarm
- Operating Hours

### Modbus TCP Monitoring

A dedicated telemetry panel for monitoring the Modbus TCP PLC endpoint.

### Performance Analytics Dashboard

An on-demand analytics readout with a monospace layout, grouped by communication endpoint:

- `[RTU1]`
- `[RTU2]`
- `[TCP]`

**Speed Metrics**
- SpeedDeviation
- SpeedAccuracy
- SpeedRatio

**Electrical Metrics**
- ThreePhaseApparentPower
- ThreePhasePowerFactor
- SinglePhaseApparentPower
- SinglePhasePowerFactor

**Load & Power Metrics**
- Torque
- PowerPerRpm
- PressurePowerIndex
- TorquePressureIndex

## Technology Stack

| Layer | Technology |
|---|---|
| Embedded Operating System | Yocto Project |
| Target Hardware | Raspberry Pi 4 |
| Application Language | C++ |
| GUI Framework | Qt 6 Widgets |
| Modbus Communication | libmodbus |
| Display Interface | HDMI |

<img width="4032" height="3024" alt="IMG_5024" src="https://github.com/user-attachments/assets/10541c00-40b0-49e3-b3eb-ed827cb68670" />
<img width="4032" height="3024" alt="IMG_5025" src="https://github.com/user-attachments/assets/09ec7c3f-7494-4f28-8821-6c7afb297e7e" />
<img width="4032" height="3024" alt="IMG_5026" src="https://github.com/user-attachments/assets/0774f3cc-7464-4fbf-9dfe-e12a345119bd" />
<img width="4032" height="3024" alt="IMG_5027" src="https://github.com/user-attachments/assets/59e86f2c-7e33-42db-8571-9eaec2cf4b01" />
