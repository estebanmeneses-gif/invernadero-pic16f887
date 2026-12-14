/**
 * @file    texto.c
 * @brief   Funciones para ir armando texto en el buffer.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 */
#include "texto.h"

char    buf[BUF_MAX + 1];
uint8_t bpos = 0;

void b_ini(void)
{
    bpos = 0;
}

void b_chr(char c)
{
    if (bpos < BUF_MAX) buf[bpos++] = c;
}

void b_txt(const char *s)
{
    while (*s && bpos < BUF_MAX) buf[bpos++] = *s++;
}

void b_num(uint16_t v)
{
    char t[5];
    uint8_t i = 0;
    // Saca los dígitos de atrás para adelante y después los pega al derecho
    do { t[i++] = (char)('0' + v % 10); v /= 10; } while (v && i < 5);
    while (i && bpos < BUF_MAX) buf[bpos++] = t[--i];
}

void b_pad(uint8_t hasta)
{
    while (bpos < hasta && bpos < BUF_MAX) buf[bpos++] = ' ';
}
