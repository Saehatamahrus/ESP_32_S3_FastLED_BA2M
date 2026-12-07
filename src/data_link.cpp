#include "data_link.h"

#include "config.h"

namespace {

// ================================================================
// TODO ESP-NOW
// 1. Tambahkan #include <esp_now.h>.
// 2. Simpan MAC address master dan daftarkan peer di setupDataLink().
// 3. Buat struct paket sensor, baterai, perintah LED, dan heartbeat.
// 4. Ganti/tambahkan log di fungsi kirim dengan esp_now_send().
// 5. Proses callback penerimaan master di file ini.
// ================================================================

}  // namespace

void setupDataLink() {
  // Saat ini belum ada transport data. Serial dan Telnet tetap menjadi
  // keluaran debug sampai ESP-NOW diaktifkan.
  logPrintf("[DATA] Link siap (debug Serial/Telnet, ESP-NOW belum aktif)\n");
}

void updateDataLink(uint32_t now) {
  (void)now;
  // Nanti dipakai untuk heartbeat, timeout master, dan antrean pengiriman.
}

void kirimSensorKananKeMaster(bool aktif) {
  logPrintf("[SENSOR_KANAN] %d\n", aktif ? 1 : 0);
  // TODO ESP-NOW: kirim status sensor kanan ke master di sini.
}

void kirimSensorKiriKeMaster(bool aktif) {
  logPrintf("[SENSOR_KIRI]  %d\n", aktif ? 1 : 0);
  // TODO ESP-NOW: kirim status sensor kiri ke master di sini.
}

void kirimStatusBateraiKeMaster(bool autoLowAlert) {
  logPrintf("[%s] Bat=%.2fV (%d%%)\n",
            autoLowAlert ? "LOW_BAT_AUTO" : "BAT_TO_MASTER",
            batteryVoltage, batteryPercent);
  // TODO ESP-NOW: kirim voltase dan persentase baterai ke master di sini.
}

