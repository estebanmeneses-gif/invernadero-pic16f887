/**
 * @file    adc.h
 * @brief   Manejo del conversor A/D de 10 bits (referencias VDD y VSS).
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 */
#ifndef ADC_H
#define ADC_H

#include "config.h"

/** @brief Pone AN1..AN3 como analógicos y prende el ADC. */
void     adc_init(void);

/**
 * @brief  Hace una sola conversión.
 * @param  canal Canal analógico a leer (0 a 13).
 * @return Valor de 0 a 1023.
 */
uint16_t adc_leer(uint8_t canal);

/**
 * @brief  Lee 8 veces el mismo canal y saca el promedio, para quitar ruido.
 * @param  canal Canal analógico a leer.
 * @return Promedio de 0 a 1023.
 */
uint16_t adc_prom(uint8_t canal);

#endif
