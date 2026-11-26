#pragma once
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

class DisplayModule {
  private:
    Adafruit_SSD1306 display;

    void drawWifiIcon(int x, int y, bool connected) {
      if (connected) {
        display.fillRect(x,     y + 6, 2, 2, SSD1306_WHITE);
        display.fillRect(x + 3, y + 4, 2, 4, SSD1306_WHITE);
        display.fillRect(x + 6, y + 1, 2, 7, SSD1306_WHITE);
      } else {
        display.setCursor(x, y);
        display.setTextSize(1);
        display.print("X");
      }
    }

    void drawTopBar(const String& istTime, bool wifiOk, int cycles) {
      display.setTextSize(1);
      display.setTextColor(SSD1306_WHITE);
      
      // Live IST Time on Left
      display.setCursor(2, 2);
      display.print(istTime);

      // Cycle Count + Wi-Fi Signal on Right
      display.setCursor(88, 2);
      display.print("C:");
      display.print(cycles);
      drawWifiIcon(116, 1, wifiOk);

      // Sleek separator line
      display.drawFastHLine(0, 12, SCREEN_WIDTH, SSD1306_WHITE);
    }

  public:
    DisplayModule() : display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET) {}

    bool begin() {
      if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        return false;
      }
      display.clearDisplay();
      display.display();
      return true;
    }

    void showBootScreen(const String& statusMsg) {
      display.clearDisplay();
      display.invertDisplay(false);
      display.setTextColor(SSD1306_WHITE);

      display.drawRoundRect(8, 8, 112, 48, 6, SSD1306_WHITE);
      display.setTextSize(2);
      display.setCursor(22, 18);
      display.print("WFH BOT");

      display.setTextSize(1);
      display.setCursor(20, 40);
      display.print(statusMsg);
      display.display();
    }

    void showTimerScreen(const String& istTime, bool wifiOk, int remainingSec, int totalSec, int cycles) {
      display.clearDisplay();
      display.invertDisplay(false);
      drawTopBar(istTime, wifiOk, cycles);

      // Subtitle pill
      display.setTextSize(1);
      display.setCursor(31, 16);
      display.print("NEXT EYE BREAK");

      // Large Centered Countdown (MM:SS)
      int mins = remainingSec / 60;
      int secs = remainingSec % 60;
      char timeBuf[6];
      sprintf(timeBuf, "%02d:%02d", mins, secs);

      display.setTextSize(3);
      display.setCursor(19, 27);
      display.print(timeBuf);

      // Modern Rounded Progress Bar
      int barMaxW = 116;
      int fillW = map(remainingSec, 0, totalSec, 0, barMaxW);
      display.drawRoundRect(6, 54, barMaxW, 8, 4, SSD1306_WHITE);
      if (fillW > 2) {
        display.fillRoundRect(6, 54, fillW, 8, 4, SSD1306_WHITE);
      }

      display.display();
    }

    void showAlarmScreen(const String& istTime, bool wifiOk, int cycles, bool flashInvert) {
      display.clearDisplay();
      drawTopBar(istTime, wifiOk, cycles);

      // Alert Frame
      display.drawRoundRect(4, 17, 120, 32, 6, SSD1306_WHITE);
      display.setTextSize(2);
      display.setCursor(14, 25);
      display.print("LOOK 20FT");

      // Action Prompt
      display.setTextSize(1);
      display.setCursor(14, 53);
      display.print("[TAP BTN TO RESET]");

      // Gentle peripheral-vision flash
      display.invertDisplay(flashInvert);
      display.display();
    }

    void powerOff() {
      display.clearDisplay();
      display.invertDisplay(false);
      display.setTextSize(1);
      display.setCursor(28, 28);
      display.print("POWERING OFF...");
      display.display();
      delay(600);

      // Completely turn off OLED pixels to save power
      display.ssd1306_command(SSD1306_DISPLAYOFF);
    }

    void powerOn() {
      display.ssd1306_command(SSD1306_DISPLAYON);
      display.clearDisplay();
      display.display();
    }
};