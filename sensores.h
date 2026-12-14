/**
 * @file    sensores.h
 * @brief   Lee todos los sensores y los pasa a unidades que se entiendan.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 */
#ifndef SENSORES_H
#define SENSORES_H

#include "config.h"

extern uint8_t  temp;               ///< Temperatura en °C (DHT11)
extern uint8_t  hum_aire;           ///< Humedad del aire en % (DHT11)
extern uint8_t  dht_valido;         ///< Se pone en 0 si el DHT11 falla 3 veces seguidas
extern uint16_t luz_raw;            ///< Lo que da el ADC con la fotorresistencia
extern uint8_t  luz;                ///< Luz en %
extern uint16_t suelo_raw;          ///< Lo que da el ADC con el HW-080
extern uint8_t  suelo;              ///< Humedad del suelo en %
extern uint16_t agua_raw;           ///< Lo que da el ADC con el sensor de agua (0 = vacío)
extern uint8_t  agua_ok;            ///< 1 si hay agua suficiente para regar

/**
 * @brief Lee los sensores y actualiza las variables de arriba.
 *
 * Se llama cada 500 ms; el DHT11 solo se lee una de cada 4 veces (cada 2 s).
 */
void sensores_leer(void);

#endif
