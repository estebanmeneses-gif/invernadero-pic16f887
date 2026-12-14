/**
 * @file    texto.h
 * @brief   Un buffer de texto que comparten la LCD y el Bluetooth.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Lo hicimos así para no usar printf, que en el PIC16 se come mucha memoria.
 * La idea es: b_ini() para empezar, se va pegando texto y números, y al final
 * se manda con lcd_buffer() o uart_buffer().
 */
#ifndef TEXTO_H
#define TEXTO_H

#include "config.h"

#define BUF_MAX 48                  ///< Letras máximas del buffer

extern char    buf[BUF_MAX + 1];    ///< El buffer
extern uint8_t bpos;                ///< Cuántas letras lleva

/** @brief Vacía el buffer para empezar a escribir de nuevo. */
void b_ini(void);

/**
 * @brief Pega una letra al final.
 * @param c La letra.
 */
void b_chr(char c);

/**
 * @brief Pega una cadena al final.
 * @param s Cadena terminada en 0.
 */
void b_txt(const char *s);

/**
 * @brief Pega un número sin signo, en decimal.
 * @param v El número (0 a 65535).
 */
void b_num(uint16_t v);

/**
 * @brief Rellena con espacios hasta cierta columna (para que quede alineado en la LCD).
 * @param hasta Columna hasta la que se rellena.
 */
void b_pad(uint8_t hasta);

#endif
