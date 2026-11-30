# MigraEase Wearable Sensor Prototype

An ESP32-C3 wearable prototype that collects optical pulse data, ambient light, and sound-level readings and reports the measurements over Bluetooth Low Energy.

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
