/*
 * lcd.c -- HD44780 16x2 LCD driver (4-bit mode) on PORTD.
 */
#include "config.h"
#include "lcd.h"

#define LCD_RS  PORTDbits.RD2
#define LCD_EN  PORTDbits.RD3

static void LCD_Pulse(void)
{
    LCD_EN = 1;
    __delay_us(5);
    LCD_EN = 0;
    __delay_us(100);
}

/* Put a 4-bit nibble onto RD4..RD7 without disturbing RS/EN on RD2/RD3. */
static void LCD_SendNibble(unsigned char nibble)
{
    PORTD = (unsigned char)((PORTD & 0x0F) | (unsigned char)(nibble << 4));
    LCD_Pulse();
}

void LCD_Cmd(unsigned char cmd)
{
    LCD_RS = 0;
    LCD_SendNibble((unsigned char)(cmd >> 4));
    LCD_SendNibble((unsigned char)(cmd & 0x0F));
    __delay_ms(2);
}

void LCD_Char(char data)
{
    LCD_RS = 1;
    LCD_SendNibble((unsigned char)((unsigned char)data >> 4));
    LCD_SendNibble((unsigned char)((unsigned char)data & 0x0F));
    __delay_us(50);
}

void LCD_String(const char *str)
{
    while (*str) {
        LCD_Char(*str++);
    }
}

void LCD_SetCursor(unsigned char row, unsigned char col)
{
    unsigned char addr = (row == 0) ? 0x80 : 0xC0;
    addr = (unsigned char)(addr + col);
    LCD_Cmd(addr);
}

void LCD_Clear(void)
{
    LCD_Cmd(0x01);
    __delay_ms(2);
}

void LCD_Uint(unsigned int value)
{
    char buf[6];
    int i = 0;

    if (value == 0) {
        LCD_Char('0');
        return;
    }
    while (value > 0 && i < 5) {
        buf[i++] = (char)('0' + (value % 10));
        value /= 10;
    }
    while (i > 0) {
        LCD_Char(buf[--i]);
    }
}

void LCD_Init(void)
{
    /* All of PORTD drives the LCD -> outputs. */
    TRISD = 0x00;
    PORTD = 0x00;

    __delay_ms(20);             /* wait for LCD power to stabilize */

    /* 4-bit init handshake */
    LCD_RS = 0;
    LCD_SendNibble(0x03); __delay_ms(5);
    LCD_SendNibble(0x03); __delay_us(150);
    LCD_SendNibble(0x03); __delay_us(150);
    LCD_SendNibble(0x02);       /* switch to 4-bit mode */

    LCD_Cmd(0x28);  /* 4-bit, 2 lines, 5x8 font */
    LCD_Cmd(0x0C);  /* display ON, cursor OFF, blink OFF */
    LCD_Cmd(0x06);  /* entry mode: increment, no shift */
    LCD_Clear();
}
