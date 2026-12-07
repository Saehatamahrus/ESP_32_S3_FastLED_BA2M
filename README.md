# Bleep LED + BA2M — ESP32-S3

## Peta modul source

| File | Tanggung jawab |
|---|---|
| `main.cpp` | Urutan `setup()` dan `loop()` |
| `config.h/.cpp` | Pin, konstanta, dan penyimpanan variabel global |
| `animasi_led.h` | Mode dan animasi LED |
| `sensor_baterai.h` | Membaca BA2M, baterai, dan tombol |
| `wireless_cmd.h` | Wi-Fi AP, OTA, Telnet, dan perintah debug |
| `data_link.h/.cpp` | Semua pengiriman data ke master; lokasi implementasi ESP-NOW nanti |

Untuk menambahkan ESP-NOW, mulai dari `data_link.cpp`. Modul sensor dan
baterai cukup memanggil antarmuka `kirim...KeMaster()` dan tidak perlu
mengetahui detail MAC address, peer, callback, atau format transport.

## Pin PCB

| Fungsi | GPIO |
|---|---:|
| Data LED kanan | 35 |
| Data LED kiri | 36 |
| BA2M NPN kanan | 37 |
| BA2M NPN kiri | 38 |

## Perilaku

- Tidak ada sensor: aurora biru/ungu bernapas dengan sparkle emas.
- Satu sensor aktif: comet cyan-emas pada sisi terkait.
- Kedua sensor aktif: gelombang simetris pelangi-emas dan flash lembut.
- Sensor memakai debounce non-blocking 30 ms; animasi sekitar 60 FPS.

## PlatformIO

1. Buka folder proyek ini dari PlatformIO.
2. Dependency **FastLED** dipasang otomatis dari `platformio.ini`.
3. Sesuaikan `NUM_LEDS_RIGHT` dan `NUM_LEDS_LEFT` di `src/main.cpp`.
4. Build: `pio run`.
5. Upload: `pio run -t upload`.
6. Serial monitor: `pio device monitor`.

Board default: `esp32-s3-devkitc-1`.

## Persiapan hardware

1. Pastikan output PCB BA2M menuju ESP32 maksimum 3,3 V. Kode menganggap output NPN/open-collector aktif-LOW dengan pull-up 3,3 V.
2. LED WS2812B memakai suplai 5 V terpisah yang memadai dan GND disatukan dengan ESP32. Jangan menyuplai seluruh strip dari pin board.

## Catatan hardware

- Jika jalur data LED 3,3 V tidak stabil terhadap WS2812B 5 V, gunakan level shifter 74AHCT125/74HCT14.
- Pasang resistor seri sekitar 220–470 ohm pada tiap jalur data dan kapasitor bulk pada suplai strip.
- Nilai `FastLED.setMaxPowerInVoltsAndMilliamps(5, 2500)` membatasi estimasi daya total; sesuaikan dengan PSU dan kabel.
