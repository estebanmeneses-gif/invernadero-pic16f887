/**
 * @file    tiempo.h
 * @brief   Reloj del sistema: un tick de 1 ms con el Timer0 y dos banderas.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * La interrupción del Timer0 (en interrupciones.c) va sumando milisegundos y
 * levanta:
 * - bandera_sensores cada 500 ms, para leer sensores y refrescar la LCD;
 * - bandera_auto cada 2000 ms, para correr una pasada del modo automático.
 */
#ifndef TIEMPO_H
#define TIEMPO_H

#include "config.h"

#define PERIODO_SENSORES_MS  500    ///< Cada cuánto se leen los sensores (ms)
#define PERIODO_AUTO_MS      2000   ///< Cada cuánto decide el modo automático (ms)

extern volatile uint32_t ms_ticks;          ///< Milisegundos desde que se prendió
extern volatile uint8_t  bandera_sensores;  ///< 1 = toca leer sensores
extern volatile uint8_t  bandera_auto;      ///< 1 = toca correr el control automático

/** @brief Configura el Timer0 para que interrumpa cada 1 ms. */
void     tiempo_init(void);

/**
 * @brief  Devuelve los ms que lleva prendido el PIC (como el millis() de Arduino).
 * @return Milisegundos desde el arranque.
 */
uint32_t millis(void);

/**
 * @brief  Dice si ya se llegó a un momento dado.
 * @param  instante Valor de millis() con el que se compara.
 * @return 1 si ese momento ya pasó, 0 si todavía no.
 */
uint8_t  vencido(uint32_t instante);

#endif
