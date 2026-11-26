#pragma once
#include <Arduino.h>
#include "driver/rtc_io.h"
#include "esp_sleep.h"

class PowerModule {
  private:
    gpio_num_t pin;

  public:
    PowerModule(uint8_t powerPin) : pin((gpio_num_t)powerPin) {}

    // Call this in setup() to release the pin from RTC sleep mode
    void begin() {
      rtc_gpio_deinit(pin);
    }

    void goToSleep() {
      // Wait until button is released so it doesn't wake immediately
      while (digitalRead(pin) == LOW) {
        delay(20);
      }
      delay(200);

      // Keep RTC peripherals powered so the internal pull-up stays active
      esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);

      // Configure pin for RTC wake-up
      rtc_gpio_init(pin);
      rtc_gpio_set_direction(pin, RTC_GPIO_MODE_INPUT_ONLY);
      rtc_gpio_pullup_en(pin);
      rtc_gpio_pulldown_dis(pin);

      // Wake up when GPIO 33 is pulled LOW (0)
      esp_sleep_enable_ext0_wakeup(pin, 0);

      Serial.println("Entering Deep Sleep...");
      Serial.flush();
      esp_deep_sleep_start();
    }
};