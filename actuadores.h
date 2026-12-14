/**
 * @file    actuadores.h
 * @brief   LED verde, ventilador, ventana (servo) y bomba de riego.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 */
#ifndef ACTUADORES_H
#define ACTUADORES_H

#include "config.h"

extern uint8_t  led_on;             ///< 1 si el LED está prendido
extern uint8_t  vent_on;            ///< 1 si el ventilador está prendido
extern uint8_t  ventana_ab;         ///< 1 si la ventana está abierta
extern uint8_t  regando;            ///< 1 mientras la bomba está regando
extern uint32_t ult_riego;          ///< millis() de cuando terminó el último riego

/// Lo que le falta al riego, en ms. Lo baja la interrupción del Timer0
/// (interrupciones.c), que apaga la bomba justo cuando llega a 0.
extern volatile uint16_t riego_ms;
/// La interrupción lo pone en 1 cuando apaga la bomba, para que el lazo principal se entere.
extern volatile uint8_t  riego_terminado;

/** @brief Deja los dos relés apagados y luego pone sus pines como salida. */
void    actuadores_init(void);

/**
 * @brief Prende o apaga el LED verde (por PWM) y lo avisa por Bluetooth.
 * @param on 1 = prender, 0 = apagar.
 */
void    lampara(uint8_t on);

/**
 * @brief Prende o apaga el ventilador con su relé y lo avisa por Bluetooth.
 * @param on 1 = prender, 0 = apagar.
 */
void    ventilador(uint8_t on);

/**
 * @brief Abre o cierra la ventana con el servo y lo avisa por Bluetooth.
 * @param abrir 1 = abrir (90°), 0 = cerrar (0°).
 */
void    ventana(uint8_t abrir);

/**
 * @brief  Prende la bomba por un tiempo fijo.
 * @param  dur_ms Cuánto tiempo regar, en ms.
 * @return 1 si arrancó; 0 si no había agua o ya estaba regando.
 */
uint8_t iniciar_riego(uint16_t dur_ms);

/**
 * @brief Cierra el riego cuando la interrupción avisa que terminó.
 *
 * También apaga la bomba si el agua se acaba a mitad del riego.
 * Se llama en cada vuelta del lazo principal.
 */
void    control_bomba(void);

#endif
