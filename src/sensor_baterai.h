#pragma once
#include "config.h"
#include "animasi_led.h"
#include "data_link.h"

uint32_t lastSendRight   = 0;
uint32_t lastSendLeft    = 0;
uint32_t lastLowBatAlert = 0;
bool     wasLowBattery   = false;

inline void prosesPengirimanSensor(uint32_t now) {
  if (sensorRight.changed) {
    lastSendRight = now;
    kirimSensorKananKeMaster(sensorRight.stable);
  } else if (sensorRight.stable && (now - lastSendRight >= SENSOR_REPEAT_MS)) {
    lastSendRight = now;
    kirimSensorKananKeMaster(true);
  }

  if (sensorLeft.changed) {
    lastSendLeft = now;
    kirimSensorKiriKeMaster(sensorLeft.stable);
  } else if (sensorLeft.stable && (now - lastSendLeft >= SENSOR_REPEAT_MS)) {
    lastSendLeft = now;
    kirimSensorKiriKeMaster(true);
  }
}

inline void updateBattery(uint32_t now, bool instant = false) {
  const uint32_t mv = analogReadMilliVolts(PIN_BATTERY_ADC);
  const float measuredV = (mv / 1000.0f) * VOLTAGE_DIVIDER_RATIO;

  batteryVoltage = instant ? measuredV : (batteryVoltage * 0.85f) + (measuredV * 0.15f);
  const float pct = ((batteryVoltage - BAT_MIN_V) / (BAT_MAX_V - BAT_MIN_V)) * 100.0f;
  batteryPercent = static_cast<int>(constrain(pct, 0.0f, 100.0f) + 0.5f);

  if (instant) return;

  const bool isLow = (batteryPercent < BAT_LOW_PERCENT);
  if (isLow && (!wasLowBattery || (now - lastLowBatAlert >= LOW_BAT_ALERT_MS))) {
    lastLowBatAlert = now;
    kirimStatusBateraiKeMaster(true);
  }
  wasLowBattery = isLow;
}

inline void handleTombol(uint32_t now) {
  tombol.update(now);

  if (tombol.changed && tombol.stable) {
    tombolDitekanSejak = now;
    restartDipicu = false;
  }

  if (tombol.stable && !restartDipicu && (now - tombolDitekanSejak >= RESTART_HOLD_MS)) {
    restartDipicu = true;
    restartESP();
  }

  if (tombol.changed && !tombol.stable && !restartDipicu) {
    setModeTes(!modeTes);
  }
}
