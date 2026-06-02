/*
 * config.h
 * -----------------------------------------------------------------------------
 * Device configuration, clock definition, and board pin map.
 *
 * TARGET: Microchip PIC16F877A (change to match YOUR custom PIC16 board).
 * TOOLCHAIN: MPLAB X + XC8
 *
 * If your board uses a different PIC16 part, update:
 *   1. The #pragma config lines below (they are part-specific).
 *   2. _XTAL_FREQ to match your oscillator.
 *   3. The pin map at the bottom.
 * -----------------------------------------------------------------------------
 */
#ifndef CONFIG_H
#define CONFIG_H

#include <xc.h>

/* ====== Oscillator frequency (used by __delay_ms / __delay_us) ====== */
#define _XTAL_FREQ 4000000UL    /* 4 MHz. Change if your crystal differs. */

/* ====== Configuration Bits (PIC16F877A) ====== */
#pragma config FOSC  = XT       /* XT for 4 MHz crystal; use HS for >4 MHz */
#pragma config WDTE  = ON       /* Watchdog Timer ENABLED  <-- key to the design */
#pragma config PWRTE = ON       /* Power-up Timer enabled (clean brown-out start) */
#pragma config BOREN = ON       /* Brown-out Reset enabled */
#pragma config LVP   = OFF      /* Low-voltage programming off (frees RB3) */
#pragma config CPD   = OFF      /* Data EEPROM protection off */
#pragma config WRT   = OFF      /* Flash write protection off */
#pragma config CP    = OFF      /* Code protection off */

/* =========================================================================
 *  PIN MAP  -- adjust to match your board layout
 * =========================================================================*/

/* --- Pump relay drive (active HIGH into relay transistor/optocoupler) --- */
#define PUMP_TRIS      TRISCbits.TRISC0
#define PUMP_PIN       PORTCbits.RC0

/* --- Status LEDs --- */
#define LED_OK_TRIS    TRISCbits.TRISC1   /* green: healthy / idle      */
#define LED_OK_PIN     PORTCbits.RC1
#define LED_PUMP_TRIS  TRISCbits.TRISC2   /* blue:  pump running        */
#define LED_PUMP_PIN   PORTCbits.RC2
#define LED_ALARM_TRIS TRISCbits.TRISC3   /* red:   fault / safety lock */
#define LED_ALARM_PIN  PORTCbits.RC3

/* --- Soil moisture sensor: analog input AN0 / RA0 --- */
#define MOISTURE_CHANNEL  0

/* --- LCD (HD44780, 4-bit) lives on PORTD:
 *       RD2 = RS, RD3 = EN, RD4..RD7 = D4..D7  (configured in lcd.c)        */

#endif /* CONFIG_H */
