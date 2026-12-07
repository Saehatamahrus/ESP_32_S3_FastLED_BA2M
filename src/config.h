#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <stdarg.h>

// =====================================================
// WiFi dan OTA
// =====================================================

extern const char *AP_SSID;
extern const char *AP_PASS;
extern const char *OTA_HOST;

// =====================================================
// Pin hardware
// =====================================================

constexpr uint8_t PIN_LED_RIGHT            = 36;
constexpr uint8_t PIN_LED_LEFT             = 35;
constexpr uint8_t PIN_LED_BATTERY_ONBOARD  = 48;

constexpr uint8_t PIN_SENSOR_RIGHT = 38;
constexpr uint8_t PIN_SENSOR_LEFT  = 37;

constexpr uint8_t PIN_BATTERY_ADC = 4;  // ADC1
constexpr uint8_t PIN_BUTTON      = 7;  // Tombol ke GND

// =====================================================
// Kalibrasi baterai Li-ion 3S
// =====================================================

constexpr float VOLTAGE_DIVIDER_RATIO = 5.0f;
constexpr float BAT_MIN_V             = 9.6f;
constexpr float BAT_MAX_V             = 12.6f;

constexpr int BAT_LOW_PERCENT = 25;

// =====================================================
// LED dan timing
// =====================================================

constexpr uint16_t NUM_LEDS   = 10;
constexpr uint8_t  BRIGHTNESS = 130;

constexpr uint16_t FRAME_MS         = 16;
constexpr uint16_t DEBOUNCE_MS      = 30;
constexpr uint16_t SENSOR_REPEAT_MS = 150;
constexpr uint16_t BAT_READ_MS      = 250;

constexpr uint32_t LOW_BAT_ALERT_MS = 10000;
constexpr uint32_t RESTART_HOLD_MS  = 5000;

// =====================================================
// Mode lampu
// =====================================================

enum ModeLampu {
  MODE_MATI    = 0,
  MODE_MERAH   = 1,
  MODE_HIJAU   = 2,
  MODE_KUNING  = 3,
  MODE_OREN    = 4,
  MODE_STANDBY = 5
};

// =====================================================
// Input dengan debounce
// =====================================================

struct DebouncedInput {
  uint8_t pin;

  bool stable    = false;
  bool candidate = false;
  bool changed   = false;

  uint32_t changedAt = 0;

  explicit DebouncedInput(uint8_t inputPin)
      : pin(inputPin) {}

  void begin() {
    pinMode(pin, INPUT_PULLUP);
    candidate = stable = rawActive();
  }

  void update(uint32_t now) {
    changed = false;

    const bool raw = rawActive();

    if (raw != candidate) {
      candidate = raw;
      changedAt = now;
    }

    if (
      candidate != stable &&
      now - changedAt >= DEBOUNCE_MS
    ) {
      stable = candidate;
      changed = true;
    }
  }

  bool rawActive() const {
    return digitalRead(pin) == LOW;
  }
};

// =====================================================
// Variabel global bersama
// =====================================================

extern WiFiServer telnetServer;
extern WiFiClient telnetClient;

extern DebouncedInput sensorRight;
extern DebouncedInput sensorLeft;
extern DebouncedInput tombol;

extern ModeLampu modeKanan;
extern ModeLampu modeKiri;

extern bool masterTerhubung;
extern bool modeTes;
extern bool otaRunning;

extern float batteryVoltage;
extern int batteryPercent;

extern uint8_t animTime;

extern uint32_t tombolDitekanSejak;
extern bool restartDipicu;

// =====================================================
// Log Serial USB dan Telnet
// =====================================================

inline void logPrintf(const char *fmt, ...) {
  char buf[160];

  va_list args;
  va_start(args, fmt);
  vsnprintf(buf, sizeof(buf), fmt, args);
  va_end(args);

  Serial.print(buf);

  if (telnetClient && telnetClient.connected()) {
    telnetClient.print(buf);
  }
}