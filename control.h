/**
 * @file    control.h
 * @brief   Modo automático del invernadero.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 */
#ifndef CONTROL_H
#define CONTROL_H

#include "config.h"

extern uint8_t modo_auto;           ///< 1 = automático, 0 = manual

/**
 * @brief Hace una pasada del control automático con lo último que leyeron los sensores.
 *
 * La dispara bandera_auto, que pone el Timer0 cada 2 s.
 */
void control_auto(void);

#endif
