# Bill of Materials

Quantities are per single watering station. Substitute equivalents freely.

| # | Item | Qty | Notes |
|---|------|-----|-------|
| 1 | Custom PIC16 dev board (PIC16F877A or similar) | 1 | The controller |
| 2 | Capacitive soil moisture sensor (analog) | 1 | Corrosion-resistant; avoids resistive-probe degradation |
| 3 | Miniature DC water pump (submersible or inline) | 1 | Match voltage to your pump supply |
| 4 | Relay module (with transistor/optocoupler driver) | 1 | Rated for the pump current |
| 5 | Flyback diode (e.g., 1N4007) | 1 | Across pump motor |
| 6 | HD44780 16x2 character LCD | 1 | 4-bit interface |
| 7 | 10 kΩ trim potentiometer | 1 | LCD contrast (V0) |
| 8 | LEDs (green, blue, red) | 3 | Status indicators |
| 9 | Resistors ~330 Ω | 3 | LED current limiting |
| 10 | 5 gallon bucket | 1 | Local water reservoir |
| 11 | Silicone/vinyl tubing | as needed | Pump outlet to plant |
| 12 | 5 V USB power supply / regulator | 1 | Logic power |
| 13 | Separate pump power supply (if pump != 5 V) | 1 | Sized to pump |
| 14 | Hookup wire, headers, perfboard/enclosure | as needed | Assembly |

### Tools
- MPLAB X IDE + XC8 compiler
- PIC programmer (PICkit, ICD, or on-board programmer)
- Multimeter (handy for sensor calibration)
