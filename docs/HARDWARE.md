# Hardware

## Embedded controller

- **Custom Microchip PIC16 development board.** The shipped firmware targets the
  **PIC16F877A** (10-bit ADC, ample I/O, easy LCD interfacing). To use a
  different PIC16 part, update the `#pragma config` lines, `_XTAL_FREQ`, and the
  pin map in `firmware/config.h`.
- USB / regulated **5 V** supply for the logic.
- Firmware handles sensor acquisition, threshold logic, pump control, and the
  watchdog-backed safety behavior.

## Sensors & inputs

- **Capacitive soil moisture sensor** with an analog output, wired to **AN0
  (RA0)**.
- The firmware averages multiple samples per measurement and requires a dry
  reading to persist across several measurements before acting, which rejects
  electrical noise and brief transients.

## Output & control

- **Miniature DC water pump**, switched by a **relay module** driven from a GPIO
  pin (default **RC0**, active high). Use a flyback diode across the motor.
- **Status LEDs:**
  - Green (RC1) — system healthy / idle
  - Blue  (RC2) — pump running
  - Red   (RC3) — fault / safety lockout (ALARM)
- **HD44780 16x2 LCD** in 4-bit mode for live moisture % and state.

## Water store

- **5 gallon bucket** as a local reservoir, with the pump inlet submerged and
  the outlet routed to the plant(s).

## Reliability features

- Hardware **Watchdog Timer** enabled; every blocking wait clears it, so a hang
  forces a clean reset with the pump OFF.
- **Latched ALARM** after repeated unsuccessful watering cycles protects the
  pump from running against an empty reservoir or a disconnected line.
