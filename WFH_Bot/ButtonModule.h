#pragma once
#include <Arduino.h>

class ButtonModule {
  private:
    uint8_t pin;
    bool lastReading = HIGH;
    bool stableState = HIGH;
    unsigned long lastDebounceTime = 0;
    const unsigned long debounceDelay = 50;

  public:
    ButtonModule(uint8_t buttonPin) : pin(buttonPin) {}

    void begin() {
      pinMode(pin, INPUT_PULLUP);
    }

    // Returns true ONCE per button press
    bool wasPressed() {
      bool reading = digitalRead(pin);
      bool pressedEvent = false;

      if (reading != lastReading) {
        lastDebounceTime = millis();
      }

      if ((millis() - lastDebounceTime) > debounceDelay) {
        if (reading != stableState) {
          stableState = reading;
          if (stableState == LOW) { // Active LOW with INPUT_PULLUP
            pressedEvent = true;
          }
        }
      }

      lastReading = reading;
      return pressedEvent;
    }
};