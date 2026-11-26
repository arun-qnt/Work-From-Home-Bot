# WFH Bot — Modular ESP32 20-20-20 Eye Care Agent

A modular, Wi-Fi-enabled desk assistant built on the **ESP-WROOM-32 NodeMCU**. It automatically syncs live **India Standard Time (IST)** on boot and runs a **20-20-20 eye-care reminder** with a modern OLED HUD, non-blocking buzzer alerts, and physical button controls.

Designed with a **module-based architecture** so new desk-bot features (weather, notifications, Pomodoro, etc.) can be added cleanly as separate header modules.

---

## Features

- **Auto IST Time Sync:** Connects to Wi-Fi on startup and fetches live Indian Standard Time (`UTC +5:30`) via NTP.
- **20-20-20 Eye Care Loop:** Tracks 20-minute work intervals with a live countdown, progress bar, and cycle counter.
- **Non-Blocking Alarm:** Plays an intermittent buzzer chime and flashes the OLED screen until acknowledged—without freezing button inputs.
- **Dual Push-Button Controls:**
  - **Reset Button (`GPIO 19`):** Silences the active alarm, increments the completed cycle count, and restarts the 20-minute timer.
  - **Power Button (`GPIO 18`):** Toggles between active mode and Soft-Off standby (OLED off, buzzer silent).
- **Modular Codebase:** Hardware drivers and UI logic are separated into independent `.h` modules for easy expansion.

---

## Hardware Requirements

- **Microcontroller:** ESP-WROOM-32 NodeMCU (30-pin or 38-pin)
- **Display:** 0.96" 4-pin I2C OLED Display (SSD1306, 128×64, `0x3C`)
- **Audio:** Passive Buzzer (5V / 3.3V)
- **Controls:** 2× Tactile Push Buttons
- **Wiring:** Jumper wires & breadboard

---

## Pinout & Wiring Diagram

### ASCII Connection Diagram (ESP-WROOM-32 NodeMCU)

```text
                    +-----------------------+
                    |    ESP-WROOM-32       |
                    |       NodeMCU         |
                    |                       |
   OLED VCC  <------+ 3V3               D23 +------> Buzzer (+)
   Common    <------+ GND               D22 +------> OLED SCL
                    |                   D21 +------> OLED SDA
                    |                   D19 +------> Reset Button (Leg 1)
                    |                   D18 +------> Power Button (Leg 1)
                    |                       |
                    +-----------+-----------+
                                |
                               GND
                                |
         +----------------------+----------------------+
         |                      |                      |
     OLED GND              Buzzer (-)        Reset & Power Buttons
                                                   (Leg 2)
