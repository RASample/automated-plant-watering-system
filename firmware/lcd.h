/*
 * lcd.h -- HD44780 16x2 LCD driver (4-bit mode).
 *
 * Wiring (see config.h notes):
 *   RS -> RD2, EN -> RD3, D4..D7 -> RD4..RD7, RW -> GND (write only)
 */
#ifndef LCD_H
#define LCD_H

void LCD_Init(void);                                  /* power-on init sequence  */
void LCD_Cmd(unsigned char cmd);                      /* send a command byte     */
void LCD_Char(char data);                             /* send a data character   */
void LCD_String(const char *str);                     /* print a null-term string*/
void LCD_SetCursor(unsigned char row, unsigned char col); /* row 0/1, col 0..15  */
void LCD_Clear(void);                                 /* clear and home          */
void LCD_Uint(unsigned int value);                    /* print unsigned integer  */

#endif /* LCD_H */
