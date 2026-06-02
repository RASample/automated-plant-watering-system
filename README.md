# Automated Plant Watering System

A self-contained, closed-loop plant watering system built around a custom
**Microchip PIC16** development board. It monitors soil moisture and
autonomously runs a small DC pump whenever hydration drops below a configurable
threshold — designed to be set up once and left running unattended for long
stretches.

The firmware leans on the PIC's **hardware Watchdog Timer** plus reading
redundancy and a latched safety lockout, so a hang, a noisy sensor, or an empty
reservoir degrades safely instead of dry-running the pump.

---

## System features

- Real-time soil moisture monitoring (averaged, noise-rejecting reads)
- Automated watering when soil moisture drops below a threshold
- 16x2 LCD showing live moisture % and system state
- Relay-driven DC water pump control
- Adjustable watering dose time, soak/settle time, and threshold
- Continuous closed-loop operation with watchdog-backed recovery
- Latched **ALARM** state if soil never recovers (empty bucket / pump / sensor fault)
- Portable low-voltage embedded design, USB-powered

---

## Hardware overview

| Block | Part |
|-------|------|
| Controller | Custom PIC16 dev board (default firmware targets **PIC16F877A**) |
| Moisture sensor | Capacitive soil moisture sensor (analog out) |
| Pump | Miniature DC water pump |
| Switching | Relay module driven from a GPIO pin |
| Display | HD44780 16x2 character LCD (4-bit mode) |
| Indicators | 3x status LEDs (OK / Pump / Alarm) |
| Reservoir | 5 gallon bucket (local water store) |
| Power | USB / regulated 5 V |

Full pin map, wiring, and bill of materials live in [`docs/`](docs/).

---

## How it works

1. Sample the capacitive sensor on **AN0** and average several reads.
2. Convert the raw 10-bit ADC value to an estimated **0–100% moisture** using two
   calibration points (dry and wet).
3. Display the value and state on the LCD / LEDs.
4. If moisture stays below `THRESHOLD_PCT` for `DRY_CONFIRM` consecutive checks,
   energize the relay to run the pump for `PUMP_RUN_MS`, then wait `SETTLE_MS`
   for the water to soak in before re-measuring.
5. If the soil never recovers after `MAX_WATER_CYCLES` doses, latch into the
   safe **ALARM** state (pump off, red LED) to protect the pump.

All blocking waits clear the watchdog. If the program ever hangs, the WDT resets
the chip and it reboots with the pump OFF.

---

## Repository layout

```
automated-plant-watering-system/
├── README.md
├── LICENSE
├── .gitignore
├── firmware/
│   ├── main.c        # closed-loop control + safety logic
│   ├── config.h      # PIC config bits, clock, pin map  (EDIT FOR YOUR BOARD)
│   ├── adc.c/.h      # 10-bit ADC driver for the moisture sensor
│   └── lcd.c/.h      # HD44780 16x2 LCD driver (4-bit)
└── docs/
    ├── HARDWARE.md   # controller + peripheral details
    ├── WIRING.md     # pin-by-pin connections
    └── BOM.md        # bill of materials
```

---

## Build & flash (MPLAB X + XC8)

1. Install [MPLAB X IDE](https://www.microchip.com/mplab/mplab-x-ide) and the
   [XC8 compiler](https://www.microchip.com/mplab/compilers).
2. Create a new **Standalone Project** → select your PIC16 device → your
   programmer (PICkit / ICD / etc.).
3. Add the files from `firmware/` to the project's source folder.
4. Confirm the target part matches the `#pragma config` lines in `config.h`
   (defaults are for PIC16F877A).
5. Build, then program the board.

> No MPLAB project files (`nbproject/`, `dist/`, `build/`) are committed — they
> are machine/IDE-specific and are ignored via `.gitignore`. Anyone cloning the
> repo just adds the four firmware files to a fresh project for their device.

---

## Calibration (do this once)

The percentage estimate depends on two raw ADC values in `firmware/main.c`:

```c
#define ADC_DRY  720u   // probe in dry air / bone-dry soil
#define ADC_WET  300u   // probe in water / fully saturated soil
```

Read your sensor in both conditions (temporarily print the raw value, or watch
it on a meter), then set `ADC_DRY` and `ADC_WET` accordingly. Capacitive sensors
typically read **higher when dry**.

Other knobs in `main.c`: `THRESHOLD_PCT`, `PUMP_RUN_MS`, `SETTLE_MS`,
`SAMPLE_INTERVAL_MS`, `DRY_CONFIRM`, `MAX_WATER_CYCLES`.

---

## Safety notes

- Keep mains/high-voltage away from this low-voltage logic. Use a properly rated
  relay/optocoupler module and a flyback diode across the pump motor.
- Verify the pump cannot run dry; the ALARM lockout is a backstop, not a
  substitute for a reservoir check.

## License

MIT — see [LICENSE](LICENSE).
