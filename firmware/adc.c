/*
 * adc.c -- 10-bit ADC driver (PIC16F877A).
 */
#include "config.h"
#include "adc.h"

void ADC_Init(void)
{
    /* ADCON1: ADFM=1 (right justified), PCFG=1110 -> AN0 analog, rest digital,
     *         VREF+ = VDD, VREF- = VSS.  => 0x8E                              */
    ADCON1 = 0x8E;

    /* ADCON0: ADCS=01 (Fosc/8, OK at 4 MHz), CHS=000 (AN0), ADON=1 => 0x41   */
    ADCON0 = 0x41;

    __delay_ms(2);   /* let the module settle */
}

unsigned int ADC_Read(unsigned char channel)
{
    /* Select channel: clear CHS2:0 then OR in the new channel */
    ADCON0 = (unsigned char)((ADCON0 & 0xC7) | ((channel & 0x07) << 3));

    __delay_us(30);                 /* acquisition time (Tacq) */

    ADCON0bits.GO_nDONE = 1;        /* start conversion */
    while (ADCON0bits.GO_nDONE) {   /* wait for completion */
        CLRWDT();                   /* keep the watchdog happy */
    }

    return (unsigned int)(((unsigned int)ADRESH << 8) | ADRESL);
}
