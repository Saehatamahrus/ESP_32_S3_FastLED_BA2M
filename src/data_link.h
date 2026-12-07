#pragma once

#include <Arduino.h>

// Satu-satunya antarmuka untuk pengiriman data keluar dari unit Bleep.
// Saat ESP-NOW diterapkan, modul sensor dan baterai tidak perlu diubah.
void setupDataLink();
void updateDataLink(uint32_t now);

void kirimSensorKananKeMaster(bool aktif);
void kirimSensorKiriKeMaster(bool aktif);
void kirimStatusBateraiKeMaster(bool autoLowAlert);

