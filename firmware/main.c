/*
 * main.c
 * -----------------------------------------------------------------------------
 * Automated Plant Watering System -- closed-loop firmware for a PIC16 board.
 *
 * Behavior:
 *   1. Periodically sample the capacitive soil moisture sensor (averaged).
 *   2. Convert the raw ADC reading to a 0..100% moisture estimate.
 *   3. Show status on the LCD and status LEDs.
 *   4. If soil stays below threshold for several consecutive checks, run the
 *      pump for a fixed dose, then wait for the water to soak in (settle).
 *   5. Enforce safety: a minimum interval between waterings, a hard cap on the
 *      number of consecutive failed dosing cycles, and a watchdog reset path.
 *
 * Redundancy / "leave it running unattended" design notes:
 *   - The hardware Watchdog Timer (WDT) is enabled in config.h. Every blocking
 *     wait clears it (CLRWDT). If the firmware ever hangs, the WDT resets the
 *     chip and the loop restarts in a safe state (pump OFF on reset).
 *   - Readings are averaged and a dry condition must be CONFIRMED across several
 *     samples before the pump runs -> rejects sensor noise / transients.
 *   - If the soil never recovers after MAX_WATER_CYCLES doses (empty reservoir,
 *     disconnected pump, or failed sensor), the system enters a latched ALARM
 *     state: pump stays OFF, red LED on. This protects the pump from dry-running.
 * -----------------------------------------------------------------------------
 */
#include "config.h"
#include "adc.h"
#include "lcd.h"

/* ============================ TUNABLE PARAMETERS ============================ */

/* --- Sensor calibration (RAW 10-bit ADC counts). CALIBRATE THESE on your rig:
 *     ADC_DRY  = reading with the probe in dry air / bone-dry soil
 *     ADC_WET  = reading with the probe in a glass of water / saturated soil
 *     For typical capacitive sensors, DRY > WET.                              */
#define ADC_DRY            720u
#define ADC_WET            300u

/* --- Control thresholds --- */
#define THRESHOLD_PCT      30u    /* water when estimated moisture < this %    */
#define SAMPLE_COUNT       8u     /* readings averaged per measurement         */
#define DRY_CONFIRM        3u     /* consecutive dry measurements before pumping*/

/* --- Timing --- */
#define SAMPLE_INTERVAL_MS 60000UL  /* time between measurements (1 min)        */
#define PUMP_RUN_MS        5000UL   /* pump ON time per dose (5 s)              */
#define SETTLE_MS          120000UL /* soak time after a dose before re-check   */

/* --- Safety --- */
#define MAX_WATER_CYCLES   5u     /* consecutive doses w/o recovery -> ALARM   */

/* =========================================================================== */

/* Clears the watchdog in 1 ms steps so long waits never trigger a WDT reset. */
static void safe_delay_ms(unsigned long ms)
{
    while (ms--) {
        __delay_ms(1);
        CLRWDT();
    }
}

/* Average several ADC samples for a stable reading. */
static unsigned int read_moisture_raw(void)
{
    unsigned long sum = 0;
    for (unsigned char i = 0; i < SAMPLE_COUNT; i++) {
        sum += ADC_Read(MOISTURE_CHANNEL);
        __delay_ms(5);
        CLRWDT();
    }
    return (unsigned int)(sum / SAMPLE_COUNT);
}

/* Map a raw ADC reading to 0..100% moisture (DRY -> 0%, WET -> 100%). */
static unsigned char raw_to_percent(unsigned int raw)
{
    if (raw >= ADC_DRY) return 0;
    if (raw <= ADC_WET) return 100;
    return (unsigned char)(((unsigned long)(ADC_DRY - raw) * 100UL)
                           / (ADC_DRY - ADC_WET));
}

static void pins_init(void)
{
    /* Make control pins outputs and drive everything to a safe OFF state. */
    PUMP_TRIS = 0;       PUMP_PIN = 0;       /* pump OFF on boot */
    LED_OK_TRIS = 0;     LED_OK_PIN = 0;
    LED_PUMP_TRIS = 0;   LED_PUMP_PIN = 0;
    LED_ALARM_TRIS = 0;  LED_ALARM_PIN = 0;
}

static void run_pump(unsigned long ms)
{
    LED_PUMP_PIN = 1;
    PUMP_PIN = 1;
    safe_delay_ms(ms);
    PUMP_PIN = 0;
    LED_PUMP_PIN = 0;
}

static void show_status(unsigned char percent, const char *state)
{
    LCD_Clear();
    LCD_SetCursor(0, 0);
    LCD_String("Moisture: ");
    LCD_Uint(percent);
    LCD_Char('%');
    LCD_SetCursor(1, 0);
    LCD_String(state);
}

/* Latched safety state: pump stays off, red LED on, WDT kept alive. */
static void enter_alarm(void)
{
    PUMP_PIN = 0;
    LED_PUMP_PIN = 0;
    LED_OK_PIN = 0;
    LED_ALARM_PIN = 1;

    LCD_Clear();
    LCD_SetCursor(0, 0);
    LCD_String("** ALARM **");
    LCD_SetCursor(1, 0);
    LCD_String("Check water/pump");

    /* Stay here safely. Power-cycle or WDT/MCLR reset to recover. */
    for (;;) {
        CLRWDT();
        LED_ALARM_PIN ^= 1;     /* slow blink to show we're alive */
        safe_delay_ms(500);
    }
}

void main(void)
{
    unsigned char dry_streak = 0;     /* consecutive dry confirmations  */
    unsigned char water_cycles = 0;   /* consecutive doses w/o recovery */

    pins_init();
    ADC_Init();
    LCD_Init();

    LCD_SetCursor(0, 0);
    LCD_String("Plant Watering");
    LCD_SetCursor(1, 0);
    LCD_String("System  v1.0");
    safe_delay_ms(2000);

    for (;;) {
        CLRWDT();

        unsigned int raw = read_moisture_raw();
        unsigned char pct = raw_to_percent(raw);

        if (pct < THRESHOLD_PCT) {
            /* Soil reads dry -- require confirmation before acting. */
            LED_OK_PIN = 0;
            if (dry_streak < DRY_CONFIRM) {
                dry_streak++;
                show_status(pct, "Dry - checking");
                safe_delay_ms(SAMPLE_INTERVAL_MS);
                continue;
            }

            /* Confirmed dry: safety check on repeated failed cycles. */
            if (water_cycles >= MAX_WATER_CYCLES) {
                enter_alarm();      /* never returns */
            }

            show_status(pct, "Watering...");
            run_pump(PUMP_RUN_MS);
            water_cycles++;
            dry_streak = 0;

            /* Let the water soak in before measuring again. */
            show_status(pct, "Soaking...");
            safe_delay_ms(SETTLE_MS);
        } else {
            /* Soil is adequately moist -- healthy idle state. */
            dry_streak = 0;
            water_cycles = 0;       /* recovery clears the safety counter */
            LED_OK_PIN = 1;
            LED_ALARM_PIN = 0;
            show_status(pct, "OK - idle");
            safe_delay_ms(SAMPLE_INTERVAL_MS);
        }
    }
}
