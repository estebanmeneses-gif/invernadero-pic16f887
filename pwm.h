/**
 * @file    pwm.h
 * @brief   CCP1 en modo PWM para el brillo del LED verde.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 */
#ifndef PWM_H
#define PWM_H

#include "config.h"

extern uint16_t led_duty;           ///< Ciclo de trabajo que tiene puesto ahora (0 a 1023)

/** @brief Arranca el Timer2 y pone el CCP1 en PWM con el LED apagado. */
void pwm_init(void);

/**
 * @brief Cambia el ciclo de trabajo del PWM.
 * @param duty Valor de 0 (apagado) a 1023 (todo prendido). Si se pasa, se deja en 1023.
 */
void pwm_set(uint16_t duty);

#endif
