#include "config.h"
#include "TimeModule.h"
#include "ButtonModule.h"
#include "BuzzerModule.h"
#include "DisplayModule.h"

// --- Initialize Modules ---
TimeModule    timeMod;
ButtonModule  buttonMod(BUTTON_PIN);       // GPIO 19: Reset Alarm
ButtonModule  powerBtn(POWER_BTN_PIN);     // GPIO 33: Power ON/OFF
BuzzerModule  buzzerMod(BUZZER_PIN);
DisplayModule displayMod;

// --- Bot State Machine ---
enum BotState {
  STATE_OFF,
  STATE_COUNTDOWN,
  STATE_ALARM_RINGING
};

BotState currentState = STATE_COUNTDOWN;
int remainingSeconds = WORK_INTERVAL_SEC;
int completedCycles = 0;

unsigned long lastSecondTick = 0;
unsigned long lastFlashTick = 0;
bool flashState = false;

void setup() {
  Serial.begin(115200);

  buttonMod.begin();
  powerBtn.begin();
  buzzerMod.begin();

  if (!displayMod.begin()) {
    Serial.println("OLED init failed!");
    for (;;);
  }

  // Step 1: Connect Wi-Fi & Fetch India Time
  displayMod.showBootScreen("Syncing IST...");
  timeMod.begin();

  if (timeMod.wifiOk()) {
    displayMod.showBootScreen("IST Synced!");
    buzzerMod.playConfirmBeep();
  } else {
    displayMod.showBootScreen("Offline Mode");
  }
  delay(1200);

  // Step 2: Start 20-Minute Countdown
  lastSecondTick = millis();
  displayMod.showTimerScreen(
    timeMod.getFormattedTime(),
    timeMod.wifiOk(),
    remainingSeconds,
    WORK_INTERVAL_SEC,
    completedCycles
  );
}

void loop() {
  unsigned long now = millis();

  // Always keep non-blocking buzzer updated
  buzzerMod.update();

  // Check Power Button (Toggle ON / OFF)
  if (powerBtn.wasPressed()) {
    if (currentState != STATE_OFF) {
      // Turn OFF
      buzzerMod.stopAlarm();
      buzzerMod.playConfirmBeep();
      displayMod.powerOff();
      currentState = STATE_OFF;
    } else {
      // Turn ON
      displayMod.powerOn();
      buzzerMod.playConfirmBeep();
      remainingSeconds = WORK_INTERVAL_SEC;
      currentState = STATE_COUNTDOWN;
      lastSecondTick = now;

      displayMod.showTimerScreen(
        timeMod.getFormattedTime(),
        timeMod.wifiOk(),
        remainingSeconds,
        WORK_INTERVAL_SEC,
        completedCycles
      );
    }
    return;
  }

  // Do nothing else while OFF
  if (currentState == STATE_OFF) return;

  // Check Reset Button (Silence Alarm & Restart Timer)
  if (buttonMod.wasPressed()) {
    if (currentState == STATE_ALARM_RINGING) {
      buzzerMod.stopAlarm();
      buzzerMod.playConfirmBeep();
      
      completedCycles++;
      remainingSeconds = WORK_INTERVAL_SEC;
      currentState = STATE_COUNTDOWN;
      lastSecondTick = now;

      displayMod.showTimerScreen(
        timeMod.getFormattedTime(),
        timeMod.wifiOk(),
        remainingSeconds,
        WORK_INTERVAL_SEC,
        completedCycles
      );
    }
  }

  // Handle Active State
  if (currentState == STATE_COUNTDOWN) {
    if (now - lastSecondTick >= 1000) {
      lastSecondTick = now;
      remainingSeconds--;

      if (remainingSeconds <= 0) {
        currentState = STATE_ALARM_RINGING;
        buzzerMod.startAlarm();
        flashState = true;
        lastFlashTick = now;
        displayMod.showAlarmScreen(timeMod.getFormattedTime(), timeMod.wifiOk(), completedCycles, flashState);
      } else {
        displayMod.showTimerScreen(
          timeMod.getFormattedTime(),
          timeMod.wifiOk(),
          remainingSeconds,
          WORK_INTERVAL_SEC,
          completedCycles
        );
      }
    }
  } 
  else if (currentState == STATE_ALARM_RINGING) {
    if (now - lastFlashTick >= 600) {
      lastFlashTick = now;
      flashState = !flashState;
      displayMod.showAlarmScreen(timeMod.getFormattedTime(), timeMod.wifiOk(), completedCycles, flashState);
    }
  }
}