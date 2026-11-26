#pragma once
#include <WiFi.h>
#include <time.h>
#include "config.h"

class TimeModule {
  public:
    bool isConnected = false;

    void begin() {
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
      unsigned long startAttempt = millis();

      // Wait up to 10 seconds for Wi-Fi
      while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 10000) {
        delay(250);
      }

      if (WiFi.status() == WL_CONNECTED) {
        isConnected = true;
        configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, NTP_SERVER_1, NTP_SERVER_2);
        
        // Wait briefly for NTP time to populate
        struct tm timeinfo;
        int retries = 0;
        while (!getLocalTime(&timeinfo) && retries < 10) {
          delay(250);
          retries++;
        }
      }
    }

    // Returns IST time formatted as "10:34 PM"
    String getFormattedTime() {
      struct tm timeinfo;
      if (!getLocalTime(&timeinfo)) {
        return "--:--";
      }
      char buffer[12];
      strftime(buffer, sizeof(buffer), "%I:%M %p", &timeinfo);
      return String(buffer);
    }

    bool wifiOk() {
      return WiFi.status() == WL_CONNECTED;
    }
};