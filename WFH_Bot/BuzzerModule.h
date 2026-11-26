#pragma once
#include <Arduino.h>

class BuzzerModule {
  private:
    uint8_t pin;
    bool isAlarmActive = false;
    unsigned long lastToneTime = 0;
    int alarmStep = 0;

  public:
    BuzzerModule(uint8_t buzzerPin) : pin(buzzerPin) {}

    void begin() {
      pinMode(pin, OUTPUT);
      noTone(pin);
    }

    void startAlarm() {
      isAlarmActive = true;
      alarmStep = 0;
      lastToneTime = 0;
    }

    void stopAlarm() {
      isAlarmActive = false;
      noTone(pin);
    }

    void playConfirmBeep() {
      tone(pin, 1046, 80); // Crisp C6 confirmation
      delay(90);
      noTone(pin);
    }

    // Call this inside loop()
    void update() {
      if (!isAlarmActive) return;

      unsigned long now = millis();
      if (now - lastToneTime >= 250) {
        lastToneTime = now;
        switch (alarmStep) {
          case 0: tone(pin, 659, 180); break; // E5
          case 1: tone(pin, 880, 180); break; // A5
          case 2: noTone(pin); break;         // Pause
          case 3: noTone(pin); break;         // Pause
        }
        alarmStep = (alarmStep + 1) % 4;
      }
    }
};