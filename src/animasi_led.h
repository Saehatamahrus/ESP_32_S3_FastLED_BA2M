#pragma once

#include <FastLED.h>
#include "config.h"

// =====================================================
// Array LED
// =====================================================

CRGB ledsRight[NUM_LEDS];
CRGB ledsLeft[NUM_LEDS];

// Satu RGB LED onboard ESP32-S3
CRGB ledBatteryOnboard[1];

// =====================================================
// Nama dan warna mode
// =====================================================

inline const char *namaMode(ModeLampu mode) {
  switch (mode) {
    case MODE_MERAH:
      return "MERAH";

    case MODE_HIJAU:
      return "HIJAU";

    case MODE_KUNING:
      return "KUNING";

    case MODE_OREN:
      return "OREN";

    case MODE_STANDBY:
      return "STANDBY";

    default:
      return "MATI";
  }
}

inline CRGB warnaMode(ModeLampu mode) {
  switch (mode) {
    case MODE_MERAH:
      return CRGB(255, 10, 0);

    case MODE_HIJAU:
      return CRGB(0, 255, 40);

    case MODE_KUNING:
      return CRGB(255, 200, 0);

    case MODE_OREN:
      return CRGB(255, 85, 0);

    case MODE_STANDBY:
      return CRGB(0, 140, 255);

    default:
      return CRGB::Black;
  }
}

// =====================================================
// Pengaturan mode lampu
// =====================================================

inline void setLampuKanan(ModeLampu mode) {
  modeKanan = mode;

  logPrintf(
    "[CMD] Lampu KANAN -> %s\n",
    namaMode(mode)
  );
}

inline void setLampuKiri(ModeLampu mode) {
  modeKiri = mode;

  logPrintf(
    "[CMD] Lampu KIRI  -> %s\n",
    namaMode(mode)
  );
}

inline void setStatusKoneksiMaster(bool terhubung) {
  masterTerhubung = terhubung;

  logPrintf(
    "[CONN] Master -> %s\n",
    terhubung ? "TERHUBUNG" : "PUTUS"
  );
}

inline void setModeTes(bool aktif) {
  modeTes = aktif;

  FastLED.clear();

  logPrintf(
    "[MODE] %s\n",
    modeTes
      ? "MODE TES AKTIF (Sensor -> LED)"
      : "MODE NORMAL"
  );
}

// =====================================================
// Restart ESP32
// =====================================================

inline void restartESP() {
  logPrintf("[SYS] Restarting ESP32...\n");

  fill_solid(
    ledsRight,
    NUM_LEDS,
    CRGB::White
  );

  fill_solid(
    ledsLeft,
    NUM_LEDS,
    CRGB::White
  );

  ledBatteryOnboard[0] = CRGB::White;

  FastLED.show();
  delay(200);

  ESP.restart();
}

// =====================================================
// Animasi startup
// =====================================================

inline void sweepSide(
  CRGB *active,
  CRGB *other,
  CRGB color,
  uint16_t stepDelayMs
) {
  for (int i = 0; i < NUM_LEDS; ++i) {
    fadeToBlackBy(active, NUM_LEDS, 80);
    fadeToBlackBy(other, NUM_LEDS, 80);

    active[i] = color;

    FastLED.show();
    delay(stepDelayMs);
  }

  for (int i = NUM_LEDS - 1; i >= 0; --i) {
    fadeToBlackBy(active, NUM_LEDS, 80);
    fadeToBlackBy(other, NUM_LEDS, 80);

    active[i] = color;

    FastLED.show();
    delay(stepDelayMs);
  }
}

inline void playStartupAnimation() {
  const CRGB blueMain = CRGB(0, 140, 255);
  const CRGB blueIce  = CRGB(40, 200, 255);

  ledBatteryOnboard[0] = CRGB::Black;

  sweepSide(
    ledsRight,
    ledsLeft,
    blueMain,
    20
  );

  sweepSide(
    ledsLeft,
    ledsRight,
    blueIce,
    20
  );

  for (uint16_t i = 0; i < NUM_LEDS; ++i) {
    ledsRight[i] = blueMain;
    ledsLeft[i]  = blueMain;

    FastLED.show();
    delay(35);
  }

  fill_solid(
    ledsRight,
    NUM_LEDS,
    CRGB(140, 220, 255)
  );

  fill_solid(
    ledsLeft,
    NUM_LEDS,
    CRGB(140, 220, 255)
  );

  FastLED.show();
  delay(150);

  for (int step = 0; step < 20; ++step) {
    fadeToBlackBy(
      ledsRight,
      NUM_LEDS,
      35
    );

    fadeToBlackBy(
      ledsLeft,
      NUM_LEDS,
      35
    );

    FastLED.show();
    delay(18);
  }

  FastLED.clear(true);
}

// =====================================================
// Indikator baterai
// =====================================================

inline CRGB getBatteryIndicatorColor() {
  // Baterai 60-100%: hijau
  if (batteryPercent >= 60) {
    return CRGB(0, 255, 40);
  }

  // Baterai 25-59%: kuning
  if (batteryPercent >= 25) {
    return CRGB(255, 190, 0);
  }

  // Baterai di bawah 25%: merah berkedip
  return (beatsin8(30) > 128)
    ? CRGB(255, 15, 0)
    : CRGB(20, 0, 0);
}

inline void updateLedBatteryOnboard(
  bool tampilkanBaterai
) {
  if (tampilkanBaterai) {
    ledBatteryOnboard[0] =
      getBatteryIndicatorColor();
  } else {
    ledBatteryOnboard[0] =
      CRGB::Black;
  }
}

// =====================================================
// Animasi aktif
// =====================================================

inline void drawComet(
  CRGB *strip,
  CRGB headColor,
  uint8_t phase
) {
  fadeToBlackBy(
    strip,
    NUM_LEDS,
    45
  );

  const uint16_t travel =
      NUM_LEDS * 2 - 2;

  uint16_t p =
      (static_cast<uint32_t>(phase) * travel) >> 8;

  if (p >= NUM_LEDS) {
    p = travel - p;
  }

  strip[p] += headColor;

  if (p > 0) {
    CRGB tail = headColor;

    strip[p - 1] +=
        tail.nscale8(150);
  }

  if (p + 1 < NUM_LEDS) {
    CRGB front = headColor;

    strip[p + 1] +=
        front.nscale8(150);
  }
}

// =====================================================
// Animasi standby
// =====================================================

inline void renderStandbyStrip(
  CRGB *strip,
  uint8_t phaseOffset
) {
  const CRGB mainColor =
      masterTerhubung
        ? CRGB(0, 140, 255)
        : CRGB(170, 0, 255);

  const uint8_t breath =
      masterTerhubung
        ? beatsin8(8, 45, 130)
        : beatsin8(24, 15, 140);

  CRGB dimBg = mainColor;
  dimBg.nscale8(16);

  // Semua 10 LED digunakan untuk animasi.
  for (uint16_t i = 0; i < NUM_LEDS; ++i) {
    const uint8_t wave =
        sin8(
          animTime * 2 +
          i * 18 +
          phaseOffset
        );

    strip[i] = blend(
      dimBg,
      mainColor,
      scale8(wave, breath)
    );
  }
}

// =====================================================
// Animasi pulse
// =====================================================

inline void renderActivePulse(
  CRGB *strip,
  CRGB color,
  bool reverseDir
) {
  CRGB dimColor = color;
  dimColor.nscale8(35);

  for (uint16_t i = 0; i < NUM_LEDS; ++i) {
    const uint16_t idx =
        reverseDir
          ? (NUM_LEDS - 1 - i)
          : i;

    const uint8_t pulse =
        sin8(
          animTime * 4 +
          idx * 16
        );

    strip[i] = blend(
      dimColor,
      color,
      pulse
    );
  }
}

// =====================================================
// Render satu strip
// =====================================================

inline void renderSatuStrip(
  CRGB *strip,
  ModeLampu mode,
  uint8_t standbyOffset
) {
  if (mode == MODE_MATI) {
    fill_solid(
      strip,
      NUM_LEDS,
      CRGB::Black
    );
  } else if (mode == MODE_STANDBY) {
    renderStandbyStrip(
      strip,
      standbyOffset
    );
  } else {
    drawComet(
      strip,
      warnaMode(mode),
      animTime * 3
    );
  }
}

// =====================================================
// Update seluruh animasi LED
// =====================================================

inline void updateAnimasiLed(uint32_t now) {
  // ---------------------------------------------
  // Indikator tahan tombol untuk restart
  // ---------------------------------------------

  if (
    tombol.stable &&
    now - tombolDitekanSejak > 600
  ) {
    const uint32_t elapsed =
        now - tombolDitekanSejak;

    const uint16_t lit = constrain(
      (elapsed * NUM_LEDS) /
          RESTART_HOLD_MS,
      1UL,
      static_cast<unsigned long>(
        NUM_LEDS
      )
    );

    fill_solid(
      ledsRight,
      NUM_LEDS,
      CRGB::Black
    );

    fill_solid(
      ledsLeft,
      NUM_LEDS,
      CRGB::Black
    );

    for (uint16_t i = 0; i < lit; ++i) {
      ledsRight[i] = CRGB::Red;
      ledsLeft[i]  = CRGB::Red;
    }

    ledBatteryOnboard[0] =
        CRGB::Black;

    FastLED.show();
    return;
  }

  // ---------------------------------------------
  // Tentukan mode efektif
  // ---------------------------------------------

  const ModeLampu effKanan =
      modeTes
        ? (
            sensorRight.stable
              ? MODE_MERAH
              : MODE_MATI
          )
        : modeKanan;

  const ModeLampu effKiri =
      modeTes
        ? (
            sensorLeft.stable
              ? MODE_MERAH
              : MODE_MATI
          )
        : modeKiri;

  const bool kananWarna =
      effKanan >= MODE_MERAH &&
      effKanan <= MODE_OREN;

  const bool kiriWarna =
      effKiri >= MODE_MERAH &&
      effKiri <= MODE_OREN;

  // ---------------------------------------------
  // Render LED strip kanan dan kiri
  // ---------------------------------------------

  if (kananWarna && kiriWarna) {
    renderActivePulse(
      ledsRight,
      warnaMode(effKanan),
      false
    );

    renderActivePulse(
      ledsLeft,
      warnaMode(effKiri),
      true
    );
  } else {
    renderSatuStrip(
      ledsRight,
      effKanan,
      0
    );

    renderSatuStrip(
      ledsLeft,
      effKiri,
      128
    );
  }

  // ---------------------------------------------
  // RGB onboard sebagai indikator baterai
  // ---------------------------------------------

  const bool tampilkanBaterai =
      modeTes ||
      effKanan == MODE_STANDBY ||
      effKiri == MODE_STANDBY;

  updateLedBatteryOnboard(
    tampilkanBaterai
  );

  FastLED.show();
}