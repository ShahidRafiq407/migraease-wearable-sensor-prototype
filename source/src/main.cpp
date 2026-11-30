// =============================================
//   MigraEase Wearable Band - ESP32-C3
//   Sensor: MAX30100/30102 | SDA=8, SCL=9
//   + BH1750 (Light) + INMP441 (Sound) + BLE
// =============================================

#include <Arduino.h>
#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#include <BH1750.h>
#include <driver/i2s.h>

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#define DEVICE_NAME         "MigraEase Band"
#define SERVICE_UUID        "12345678-1234-1234-1234-123456789abc"
#define CHARACTERISTIC_UUID "87654321-4321-4321-4321-cba987654321"

#define SDA_PIN  8
#define SCL_PIN  9
#define I2S_SCK  2
#define I2S_WS   3
#define I2S_SD   4
#define I2S_PORT I2S_NUM_0

#define REPORTING_PERIOD_MS    2000
#define SOUND_READ_INTERVAL_MS  500

PulseOximeter     pox;
BH1750            lightMeter;
BLECharacteristic* pCharacteristic;

bool          deviceConnected          = false;
bool          bh1750_ready             = false;
float         beatsPerMinute           = 0;
float         spo2Value                = 0;
bool          fingerDetected           = false;
bool          fingerPreviouslyDetected = false;
unsigned long fingerPlacedTime         = 0;
uint32_t      lastReport               = 0;
int           cachedSoundLevel         = 0;
uint32_t      lastSoundRead            = 0;

// =====================================
// BLE CALLBACKS
// =====================================

class MyServerCallbacks : public BLEServerCallbacks
{
  void onConnect(BLEServer* pServer) {
    deviceConnected = true;
    Serial.println("Flutter Connected");
  }
  void onDisconnect(BLEServer* pServer) {
    deviceConnected = false;
    BLEDevice::startAdvertising();
    Serial.println("Flutter Disconnected");
  }
};

// =====================================
// BEAT CALLBACK
// =====================================

void onBeatDetected() {
  Serial.print("Beat BPM: ");
  Serial.println(pox.getHeartRate());
}

// =====================================
// HELPERS
// =====================================

float getAverageLux() {
  if (!bh1750_ready) return 0.0;
  return lightMeter.readLightLevel();
}

void init_i2s_mic() {
  const i2s_config_t i2s_config = {
    .mode                 = i2s_mode_t(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate          = 16000,
    .bits_per_sample      = i2s_bits_per_sample_t(32),
    .channel_format       = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = i2s_comm_format_t(I2S_COMM_FORMAT_STAND_I2S),
    .intr_alloc_flags     = 0,
    .dma_buf_count        = 8,
    .dma_buf_len          = 128,
    .use_apll             = false
  };
  i2s_driver_install(I2S_PORT, &i2s_config, 0, NULL);

  const i2s_pin_config_t pin_config = {
    .bck_io_num   = I2S_SCK,
    .ws_io_num    = I2S_WS,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num  = I2S_SD
  };
  i2s_set_pin(I2S_PORT, &pin_config);
  i2s_start(I2S_PORT);
}

void updateSoundCache() {
  if (millis() - lastSoundRead < SOUND_READ_INTERVAL_MS) return;
  lastSoundRead = millis();

  size_t  bytesIn = 0;
  int32_t i2s_buffer[32];

  esp_err_t result = i2s_read(I2S_PORT, &i2s_buffer, sizeof(i2s_buffer), &bytesIn, 0);

  if (result == ESP_OK && bytesIn > 0) {
    long sum          = 0;
    int  samples_read = bytesIn / 4;
    for (int i = 0; i < samples_read; i++) {
      sum += abs(i2s_buffer[i] >> 14);
    }
    if (samples_read > 0) {
      int amplitude    = sum / samples_read;
      cachedSoundLevel = constrain(map(amplitude, 0, 5000, 0, 100), 0, 100);
    }
  }
}

// =====================================
// SETUP
// =====================================

void setup() {
  Serial.begin(115200);
  delay(3000);

  // BLE pehle
  BLEDevice::init(DEVICE_NAME);
  BLEServer* pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());
  BLEService* pService = pServer->createService(SERVICE_UUID);
  pCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_NOTIFY
  );
  pCharacteristic->addDescriptor(new BLE2902());
  pService->start();
  BLEAdvertising* pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  BLEDevice::startAdvertising();

  delay(200);

  // I2C + sensors
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);
  delay(200);

  // MAX30100 init
  if (!pox.begin()) {
    Serial.println("MAX30102 FAIL");
    while (1) delay(1000);
  }
  pox.setIRLedCurrent(MAX30100_LED_CURR_50MA);
  pox.setOnBeatDetectedCallback(onBeatDetected);
  Serial.println("MAX30102 Initialized");   // <-- client format

  // BH1750 init
  if (lightMeter.begin()) {
    bh1750_ready = true;
    Serial.println("BH1750 Initialized");   // <-- client format
  } else {
    bh1750_ready = false;
    Serial.println("BH1750 NOT FOUND");
  }

  // INMP441
  init_i2s_mic();

  // BLE ready -- last line
  Serial.println("BLE Ready");              // <-- client format
}

// =====================================
// LOOP
// =====================================

void loop() {
  pox.update();
  updateSoundCache();

  if (millis() - lastReport > REPORTING_PERIOD_MS) {
    lastReport = millis();

    beatsPerMinute = pox.getHeartRate();
    spo2Value      = pox.getSpO2();

    bool nowFingerDetected = (beatsPerMinute > 0 || spo2Value > 0);

    if (nowFingerDetected && !fingerPreviouslyDetected) {
      fingerPlacedTime = millis();
      Serial.println("Finger Detected - Stabilizing...");  // <-- client format
    }

    if (!nowFingerDetected && fingerPreviouslyDetected) {
      beatsPerMinute   = 0;
      spo2Value        = 0;
      fingerPlacedTime = 0;
    }

    fingerDetected           = nowFingerDetected;
    fingerPreviouslyDetected = nowFingerDetected;

    float lux        = getAverageLux();
    int   soundLevel = cachedSoundLevel;

    bool stableData =
      fingerDetected &&
      (fingerPlacedTime > 0) &&
      (millis() - fingerPlacedTime > 5000) &&
      (beatsPerMinute > 45 && beatsPerMinute < 180);

    // Serial -- exact client format, 0/1 not YES/NO
    Serial.printf("IR: %d | Finger: %d | HR: %d | Light: %d | Sound: %d | Stable: %d\n",
      (int)beatsPerMinute,
      fingerDetected ? 1 : 0,
      (int)beatsPerMinute,
      (int)lux,
      soundLevel,
      stableData ? 1 : 0
    );

    // BLE
    if (deviceConnected && stableData) {
      String data =
        String((int)beatsPerMinute) + "," +
        String((int)spo2Value)      + "," +
        String((int)lux)            + "," +
        String(soundLevel)          + ",1";
      pCharacteristic->setValue(data.c_str());
      pCharacteristic->notify();
      Serial.print("BLE Sent: ");
      Serial.println(data);
    }
    else if (deviceConnected && !stableData) {
      String data = "0,0,0,0,0";
      pCharacteristic->setValue(data.c_str());
      pCharacteristic->notify();
    }
  }
}
