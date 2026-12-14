/**
 * @file    dht11.h
 * @brief   Sensor de temperatura y humedad DHT11 (un solo cable, en RA0).
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 */
#ifndef DHT11_H
#define DHT11_H

#include "config.h"

#define DHT_OK       0              ///< Lectura buena
#define DHT_ERROR    1              ///< No contestó o el checksum no cuadró
#define DHT_OCUPADO  2              ///< El servo se está moviendo, toca intentar después

extern uint8_t dht_temp;            ///< Última temperatura leída, en °C
extern uint8_t dht_hum;             ///< Última humedad relativa leída, en %

/** @brief Deja la línea del DHT11 libre (como entrada). */
void    dht11_init(void);

/**
 * @brief  Le pide un dato al DHT11 y lo lee.
 *
 * Si sale bien, actualiza dht_temp y dht_hum.
 * @return DHT_OK, DHT_ERROR o DHT_OCUPADO.
 */
uint8_t dht11_leer(void);

#endif
