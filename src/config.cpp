#include "config.h"

const char *AP_SSID  = "BLEEP-LED-OTA";
const char *AP_PASS  = "12345678";
const char *OTA_HOST = "bleep-led";

WiFiServer telnetServer(23);
WiFiClient telnetClient;

DebouncedInput sensorRight{PIN_SENSOR_RIGHT};
DebouncedInput sensorLeft{PIN_SENSOR_LEFT};
DebouncedInput tombol{PIN_BUTTON};

ModeLampu modeKanan       = MODE_MATI;
ModeLampu modeKiri        = MODE_MATI;
bool      masterTerhubung = true;
bool      modeTes         = false;
bool      otaRunning      = false;

float batteryVoltage = 12.0f;
int   batteryPercent = 80;

uint8_t  animTime           = 0;
uint32_t tombolDitekanSejak = 0;
bool     restartDipicu      = false;

