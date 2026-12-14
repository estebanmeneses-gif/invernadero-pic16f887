/**
 * @file    lcd.c
 * @brief   Driver de la LCD 16x2 (HD44780, 4 bits).
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Conexión: RS = RD0, E = RD1, D4..D7 = RD4..RD7 y RW a tierra, porque
 * solo escribimos.
 *
 * Como la pila del PIC16F887 es de 8 niveles, el pulso de E es una macro y
 * lcd_buffer() no llama a ninguna otra función.
 */
#include "lcd.h"
#include "texto.h"

/// Pulso en E para que la LCD lea lo que hay en D4..D7.
#define LCD_PULSO()   do { LCD_EN = 1; __delay_us(2); LCD_EN = 0; __delay_us(50); } while (0)
/// Pone los 4 bits altos de v en RD4..RD7 sin tocar RD0..RD3.
#define LCD_NIBBLE_ALTO(v) (PORTD = (uint8_t)((PORTD & 0x0F) | ((v) & 0xF0)))
/// Pone los 4 bits bajos de v en RD4..RD7 sin tocar RD0..RD3.
#define LCD_NIBBLE_BAJO(v) (PORTD = (uint8_t)((PORTD & 0x0F) | (uint8_t)((v) << 4)))

void lcd_escribir(uint8_t v, uint8_t rs)
{
    LCD_RS = rs ? 1 : 0;
    LCD_NIBBLE_ALTO(v);
    LCD_PULSO();
    LCD_NIBBLE_BAJO(v);
    LCD_PULSO();
    if (!rs && v < 4) __delay_ms(2);        // borrar y volver al inicio se demoran más
}

void lcd_init(void)
{
    __delay_ms(20);
    LCD_RS = 0;
    LCD_EN = 0;
    LCD_NIBBLE_ALTO(0x30); LCD_PULSO(); __delay_ms(5);
    LCD_PULSO(); __delay_us(200);
    LCD_PULSO();
    LCD_NIBBLE_ALTO(0x20); LCD_PULSO();     // aquí queda en 4 bits
    lcd_escribir(0x28, 0);                  // 4 bits, 2 líneas, letras de 5x8
    lcd_escribir(0x0C, 0);                  // pantalla prendida, sin cursor
    lcd_escribir(0x06, 0);                  // el cursor avanza solo a la derecha
    lcd_escribir(0x01, 0);                  // borrar todo
}

void lcd_buffer(uint8_t fila)
{
    uint8_t i, v;
    while (bpos < 16) buf[bpos++] = ' ';
    v = fila ? 0xC0 : 0x80;                 // lo primero es la dirección de la fila (comando)
    LCD_RS = 0;
    for (i = 0; i <= 16; i++) {
        LCD_NIBBLE_ALTO(v);
        LCD_PULSO();
        LCD_NIBBLE_BAJO(v);
        LCD_PULSO();
        LCD_RS = 1;                         // y de ahí en adelante las 16 letras (datos)
        if (i < 16) v = (uint8_t)buf[i];
    }
}

void lcd_linea(uint8_t fila, const char *s)
{
    bpos = 0;
    while (*s && bpos < 16) buf[bpos++] = *s++;
    lcd_buffer(fila);
}
