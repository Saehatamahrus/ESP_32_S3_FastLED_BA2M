#include "config.h"
#include "animasi_led.h"
#include "data_link.h"
#include "sensor_baterai.h"
#include "wireless_cmd.h"

uint32_t lastFrame   = 0;
uint32_t lastBatRead = 0;

void setup() {
  Serial.begin(115200);

  // ---------------------------------------------
  // Input sensor dan tombol
  // ---------------------------------------------

  sensorRight.begin();
  sensorLeft.begin();
  tombol.begin();

  // ---------------------------------------------
  // ADC baterai
  // ---------------------------------------------

  analogSetPinAttenuation(
    PIN_BATTERY_ADC,
    ADC_11db
  );

  updateBattery(
    millis(),
    true
  );

  // ---------------------------------------------
  // LED strip kanan
  // ---------------------------------------------

  FastLED.addLeds<
    WS2812B,
    PIN_LED_RIGHT,
    GRB
  >(
    ledsRight,
    NUM_LEDS
  );

  // ---------------------------------------------
  // LED strip kiri
  // ---------------------------------------------

  FastLED.addLeds<
    WS2812B,
    PIN_LED_LEFT,
    GRB
  >(
    ledsLeft,
    NUM_LEDS
  );

  // ---------------------------------------------
  // RGB LED onboard sebagai indikator baterai
  // ---------------------------------------------

  FastLED.addLeds<
    WS2812B,
    PIN_LED_BATTERY_ONBOARD,
    GRB
  >(
    ledBatteryOnboard,
    1
  );

  FastLED.setBrightness(
    BRIGHTNESS
  );

  FastLED.setMaxPowerInVoltsAndMilliamps(
    5,
    2500
  );

  FastLED.clear(true);

  // ---------------------------------------------
  // Startup
  // ---------------------------------------------

  playStartupAnimation();

  setupWireless();
  setupDataLink();

  logPrintf(
    "Ready! Default: MATI. "
    "Ketik R0..R5, L0..L5, "
    "ALL0..ALL5, BAT, INFO, RESTART.\n"
  );
}

void loop() {
  // ---------------------------------------------
  // WiFi, OTA, dan Telnet
  // ---------------------------------------------

  ArduinoOTA.handle();
  handleTelnet();

  if (otaRunning) {
    return;
  }

  bacaPerintahMasuk();

  const uint32_t now = millis();

  updateDataLink(now);
  handleTombol(now);

  // ---------------------------------------------
  // Sensor kanan dan kiri
  // ---------------------------------------------

  sensorRight.update(now);
  sensorLeft.update(now);

  prosesPengirimanSensor(now);

  // ---------------------------------------------
  // Pembacaan baterai
  // ---------------------------------------------

  if (
    now - lastBatRead >=
    BAT_READ_MS
  ) {
    lastBatRead = now;
    updateBattery(now);
  }

  // ---------------------------------------------
  // Frame animasi LED
  // ---------------------------------------------

  if (
    now - lastFrame <
    FRAME_MS
  ) {
    return;
  }

  lastFrame = now;
  ++animTime;

  updateAnimasiLed(now);
}