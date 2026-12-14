/**
 * @file    lcd.h
 * @brief   Manejo de la LCD 16x2 (controlador HD44780) en modo de 4 bits por PORTD.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 */
#ifndef LCD_H
#define LCD_H

#include "config.h"

/** @brief Hace la secuencia de arranque de la LCD y la deja en 4 bits, 2 líneas y sin cursor. */
void lcd_init(void);

/**
 * @brief Manda un byte a la LCD en dos mitades de 4 bits.
 * @param v  El byte a mandar.
 * @param rs 0 si es un comando, 1 si es una letra.
 */
void lcd_escribir(uint8_t v, uint8_t rs);

/**
 * @brief Escribe los 16 primeros caracteres de buf (ver texto.h) en una fila.
 *
 * Si buf tiene menos de 16, se completa con espacios.
 * @param fila 0 = arriba, 1 = abajo.
 */
void lcd_buffer(uint8_t fila);

/**
 * @brief Escribe una cadena en una fila (lo que sobre de 16 se corta).
 * @param fila 0 = arriba, 1 = abajo.
 * @param s    Cadena terminada en 0.
 */
void lcd_linea(uint8_t fila, const char *s);

#endif
