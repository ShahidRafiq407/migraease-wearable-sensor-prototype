# MigraEase Wearable Sensor Prototype

An ESP32-C3 wearable prototype that collects optical pulse data, ambient light, and sound-level readings and reports the measurements over Bluetooth Low Energy.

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
