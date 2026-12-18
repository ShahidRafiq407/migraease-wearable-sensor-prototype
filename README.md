# MigraEase Wearable Sensor Prototype

An ESP32-C3 wearable prototype that collects optical pulse data, ambient light, and sound-level readings and reports the measurements over Bluetooth Low Energy.

**Full build guide:** wiring, parts list, firmware notes and bench photos are in the [complete MigraEase Wearable Sensor Prototype guide on SMB Robotics](https://smbrobotic.com/robotics-build-guides/migraease-wearable-sensor-prototype/).

![MigraEase sensor assembly with its controller, battery, and wired sensor modules](assets/project.webp)

**Stage** · Bench prototype

## System overview

```mermaid
flowchart TD
    n0["Optical, light and sound sensors"] --> n1["ESP32-C3 sampling"]
    n1["ESP32-C3 sampling"] --> n2["Reading summaries"]
    n2["Reading summaries"] --> n3["Bluetooth Low Energy telemetry"]
```

## Project notes

- The design combines a MAX3010x optical sensor, BH1750 light sensor, and an INMP441 I2S microphone.
- The readings support review of the sensors and data collection.

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| ESP32-C3 DevKitM-1 | Sensor acquisition and BLE | PlatformIO esp32-c3-devkitm-1 |
| MAX3010x optical module | Optical sensor input | The source uses MAX30100lib and lists MAX30100/30102 |
| BH1750 | Ambient light measurement | I2C sensor |
| INMP441 | Sound-level sampling | I2S microphone |

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| ESP32-C3-DevKitM-1 | MAX3010x and BH1750 SDA | GPIO8 | I2C data |
| ESP32-C3-DevKitM-1 | MAX3010x and BH1750 SCL | GPIO9 | I2C clock |
| ESP32-C3-DevKitM-1 | INMP441 SCK | GPIO2 | I2S bit clock |
| ESP32-C3-DevKitM-1 | INMP441 WS | GPIO3 | I2S word-select clock |
| ESP32-C3-DevKitM-1 | INMP441 SD | GPIO4 | ESP32-C3 I2S data input |

## Setup and verification

1. Use the PlatformIO environment in the repository and install its declared sensor libraries.
2. Check the light and sound-level channels on a bench, then verify that the readings are reflected in the BLE updates.
3. Check behavior with no optical sensor contact. Treat all values as experimental sensor telemetry.

## Configuration notes

- The project is a sensor logging experiment. The code does not implement or validate a migraine diagnosis or prediction method.
- The microphone path forms sound-level readings. The published guide does not describe recording conversations.

## Source files

- [source/platformio.ini](source/platformio.ini)
- [source/src/main.cpp](source/src/main.cpp)

## Release notes

- The original firmware and its PlatformIO dependencies are included. The photo shows the assembled sensor prototype. No medical diagnosis or predictive performance is established.

## Project images

![Original bench photograph of the assembled ESP32-C3 wearable sensor prototype.](assets/media/wearable-sensor-prototype.webp)
*Original bench photograph of the assembled ESP32-C3 wearable sensor prototype.*

## Built by SMB Robotics

This project was built and tested by [SMB Robotics](https://smbrobotic.com/), an engineering team in Pakistan. Browse more open builds in our [ESP32 project ideas we have actually built](https://smbrobotic.com/esp32-project-ideas/). Need a custom version? See our [custom robotics services](https://smbrobotic.com/custom-robotics-services/) and [custom PCB design services](https://smbrobotic.com/custom-pcb-design-services/).
