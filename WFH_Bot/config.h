#pragma once

// --- Wi-Fi Credentials ---
#define WIFI_SSID       "Arun_S_4G"
#define WIFI_PASSWORD   "Arun2019@"

// --- India Standard Time (IST = UTC + 5:30 = 19800 seconds) ---
#define GMT_OFFSET_SEC      19800
#define DAYLIGHT_OFFSET_SEC 0
#define NTP_SERVER_1        "pool.ntp.org"
#define NTP_SERVER_2        "time.nist.gov"

// --- Hardware Pins ---
#define BUZZER_PIN      23
#define BUTTON_PIN      19
#define POWER_BTN_PIN   18   // Power ON / OFF Button (Must be an RTC GPIO)
#define SCREEN_WIDTH    128
#define SCREEN_HEIGHT   64
#define OLED_RESET      -1
#define SCREEN_ADDRESS  0x3C

// --- 20-20-20 Timer Settings ---
// Tip: Change to 10 (seconds) for quick testing, then set back to 20 * 60
#define WORK_INTERVAL_SEC  (20 * 60)
// #define WORK_INTERVAL_SEC  20