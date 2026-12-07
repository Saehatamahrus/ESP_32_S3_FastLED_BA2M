#pragma once
#include <ArduinoOTA.h>
#include <string.h>
#include "config.h"
#include "animasi_led.h"
#include "sensor_baterai.h"

char    cmdBuffer[32];
uint8_t cmdLength = 0;

inline void handleTelnet() {
  if (telnetServer.hasClient()) {
    if (telnetClient) telnetClient.stop();
    telnetClient = telnetServer.available();
    telnetClient.println("[TELNET] Siap! Ketik: R0..R5, L0..L5, ALL0..ALL5, BAT, INFO, RESTART");
  }
}
info
inline const char *namaResetReason(esp_reset_reason_t reason) {
  switch (reason) {
    case ESP_RST_POWERON:  return "POWER_ON";
    case ESP_RST_EXT:      return "TOMBOL_RESET";
    case ESP_RST_SW:       return "SOFTWARE_RESTART";
    case ESP_RST_PANIC:    return "CRASH_PANIC";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:      return "WATCHDOG";
    case ESP_RST_BROWNOUT: return "BROWNOUT (Tegangan Drop)";
    default:               return "LAINNYA";
  }
}

inline void cetakInfoInternal() {
  const uint32_t detik = millis() / 1000;
  logPrintf("=== INFO INTERNAL ESP32-S3 ===\n");
  logPrintf("Chip       : %s (%u MHz)\n", ESP.getChipModel(), ESP.getCpuFreqMHz());
  logPrintf("MAC Addr   : %s\n", WiFi.macAddress().c_str());
  logPrintf("Suhu Chip  : %.1f C\n", temperatureRead());
  logPrintf("Reset Lalu : %s\n", namaResetReason(esp_reset_reason()));
  logPrintf("Uptime     : %lu detik\n", static_cast<unsigned long>(detik));
  logPrintf("Free RAM   : %lu bytes (Min: %lu)\n",
            static_cast<unsigned long>(ESP.getFreeHeap()),
            static_cast<unsigned long>(ESP.getMinFreeHeap()));
  logPrintf("Client AP  : %u perangkat\n", WiFi.softAPgetStationNum());
  logPrintf("Baterai    : %.2fV (%d%%)\n", batteryVoltage, batteryPercent);
  logPrintf("==============================\n");
}

inline void prosesPerintahTeks(const char *cmd) {
  if (strcasecmp(cmd, "R0") == 0)         setLampuKanan(MODE_MATI);
  else if (strcasecmp(cmd, "R1") == 0)    setLampuKanan(MODE_MERAH);
  else if (strcasecmp(cmd, "R2") == 0)    setLampuKanan(MODE_HIJAU);
  else if (strcasecmp(cmd, "R3") == 0)    setLampuKanan(MODE_KUNING);
  else if (strcasecmp(cmd, "R4") == 0)    setLampuKanan(MODE_OREN);
  else if (strcasecmp(cmd, "R5") == 0)    setLampuKanan(MODE_STANDBY);

  else if (strcasecmp(cmd, "L0") == 0)    setLampuKiri(MODE_MATI);
  else if (strcasecmp(cmd, "L1") == 0)    setLampuKiri(MODE_MERAH);
  else if (strcasecmp(cmd, "L2") == 0)    setLampuKiri(MODE_HIJAU);
  else if (strcasecmp(cmd, "L3") == 0)    setLampuKiri(MODE_KUNING);
  else if (strcasecmp(cmd, "L4") == 0)    setLampuKiri(MODE_OREN);
  else if (strcasecmp(cmd, "L5") == 0)    setLampuKiri(MODE_STANDBY);

  else if (strcasecmp(cmd, "ALL0") == 0)  { setLampuKanan(MODE_MATI);    setLampuKiri(MODE_MATI); }
  else if (strcasecmp(cmd, "ALL1") == 0)  { setLampuKanan(MODE_MERAH);   setLampuKiri(MODE_MERAH); }
  else if (strcasecmp(cmd, "ALL2") == 0)  { setLampuKanan(MODE_HIJAU);   setLampuKiri(MODE_HIJAU); }
  else if (strcasecmp(cmd, "ALL3") == 0)  { setLampuKanan(MODE_KUNING);  setLampuKiri(MODE_KUNING); }
  else if (strcasecmp(cmd, "ALL4") == 0)  { setLampuKanan(MODE_OREN);    setLampuKiri(MODE_OREN); }
  else if (strcasecmp(cmd, "ALL5") == 0)  { setLampuKanan(MODE_STANDBY); setLampuKiri(MODE_STANDBY); }

  else if (strcasecmp(cmd, "BAT") == 0)   kirimStatusBateraiKeMaster(false);
  else if (strcasecmp(cmd, "INFO") == 0)  cetakInfoInternal();
  else if (strcasecmp(cmd, "TEST1") == 0) setModeTes(true);
  else if (strcasecmp(cmd, "TEST0") == 0) setModeTes(false);
  else if (strcasecmp(cmd, "CONN1") == 0) setStatusKoneksiMaster(true);
  else if (strcasecmp(cmd, "CONN0") == 0) setStatusKoneksiMaster(false);
  else if (strcasecmp(cmd, "RESTART") == 0 || strcasecmp(cmd, "REBOOT") == 0) restartESP();
  else if (strlen(cmd) > 0) {
    logPrintf("[CMD] Format: R0..R5, L0..L5, ALL0..ALL5, BAT, INFO, TEST1/0, CONN1/0, RESTART\n");
  }
}

inline void bacaPerintahMasuk() {
  auto bacaStream = [](Stream &s) {
    while (s.available()) {
      const char c = static_cast<char>(s.read());
      if (c == '\n' || c == '\r') {
        if (cmdLength > 0) {
          cmdBuffer[cmdLength] = '\0';
          prosesPerintahTeks(cmdBuffer);
          cmdLength = 0;
        }
      } else if (c >= 32 && c <= 126 && cmdLength < sizeof(cmdBuffer) - 1) {
        cmdBuffer[cmdLength++] = c;
      }
    }
  };

  bacaStream(Serial);
  if (telnetClient && telnetClient.connected()) {
    bacaStream(telnetClient);
  }
}

inline void setupWireless() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  logPrintf("AP aktif! SSID: %s | IP: %s\n", AP_SSID, WiFi.softAPIP().toString().c_str());

  telnetServer.begin();
  telnetServer.setNoDelay(true);

  ArduinoOTA.setHostname(OTA_HOST);
  ArduinoOTA.onStart([]() {
    otaRunning = true;
    FastLED.clear(true);
    logPrintf("[OTA] Mulai update wireless...\n");
  });
  ArduinoOTA.onProgress([](unsigned int progress, unsigned int total) {
    const uint16_t lit = (progress * NUM_LEDS) / total;
    fill_solid(ledsRight, NUM_LEDS, CRGB::Black);
    fill_solid(ledsLeft,  NUM_LEDS, CRGB::Black);
    for (uint16_t i = 0; i < lit && i < NUM_LEDS; ++i) {
      ledsRight[i] = CRGB::Green;
      ledsLeft[i]  = CRGB::Green;
    }
    FastLED.show();
  });
  ArduinoOTA.onEnd([]() {
    otaRunning = false;
    fill_solid(ledsRight, NUM_LEDS, CRGB::Cyan);
    fill_solid(ledsLeft,  NUM_LEDS, CRGB::Cyan);
    FastLED.show();
    logPrintf("\n[OTA] Selesai! Rebooting...\n");
  });
  ArduinoOTA.onError([](ota_error_t error) {
    otaRunning = false;
    fill_solid(ledsRight, NUM_LEDS, CRGB::Red);
    fill_solid(ledsLeft,  NUM_LEDS, CRGB::Red);
    FastLED.show();
    logPrintf("[OTA] Error[%u]\n", error);
  });
  ArduinoOTA.begin();
}
kekekeke