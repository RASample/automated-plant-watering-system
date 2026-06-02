# Wiring

> Pin assignments match `firmware/config.h`. Change them in one place if your
> board differs.

## Pin map (PIC16F877A default)

| Function            | PIC pin | Notes                                        |
|---------------------|---------|----------------------------------------------|
| Moisture sensor AOUT| RA0/AN0 | Analog input, 0–5 V                          |
| Pump relay IN       | RC0     | Active HIGH to relay/optocoupler module      |
| LED — OK (green)    | RC1     | Series resistor ~330 Ω to GND                |
| LED — Pump (blue)   | RC2     | Series resistor ~330 Ω to GND                |
| LED — Alarm (red)   | RC3     | Series resistor ~330 Ω to GND                |
| LCD RS              | RD2     | HD44780                                      |
| LCD EN              | RD3     | HD44780                                      |
| LCD D4–D7           | RD4–RD7 | HD44780 4-bit data                           |
| LCD RW              | GND     | Write-only mode                              |
| LCD VSS / VDD       | GND/5V  | Backlight via its own resistor               |
| LCD V0 (contrast)   | pot     | 10 kΩ pot between 5 V and GND                |

## Sensor

```
Capacitive sensor    PIC
  VCC ----------------- 5V
  GND ----------------- GND
  AOUT ---------------- RA0 / AN0
```

## Pump + relay (low-voltage logic, isolated switching)

```
PIC RC0 ---> Relay module IN
Relay module VCC/GND ---> 5V / GND (logic side)
Relay COM/NO -------------> switches pump supply (+)
Pump (-) -----------------> pump supply (-)
Flyback diode across the pump motor terminals (cathode to +).
```

Keep the pump's supply rail separate from / adequately decoupled from the logic
supply so motor inrush doesn't brown out the MCU.

## Block diagram

```
 [Capacitive sensor] --AN0--> [ PIC16 ] --RC0--> [Relay] --> [DC pump] --> plant
                                  |  \
                              PORTD   RC1/2/3
                                  |      |
                               [LCD]  [LEDs]

                         Water: 5 gal bucket --> pump inlet
```
