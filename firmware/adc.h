/*
 * adc.h -- 10-bit ADC driver for the capacitive soil moisture sensor.
 */
#ifndef ADC_H
#define ADC_H

/* Configure the ADC module (AN0 analog, right-justified, VREF = VDD/VSS). */
void ADC_Init(void);

/* Perform a single 10-bit conversion on the given channel (0..7).
 * Returns a value 0..1023. Clears the watchdog while waiting. */
unsigned int ADC_Read(unsigned char channel);

#endif /* ADC_H */
