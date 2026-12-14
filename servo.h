/**
 * @file    servo.h
 * @brief   Servo de la ventana con el CCP2 en modo comparación y el Timer1.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * El pulso lo saca el hardware del CCP2. La interrupción (interrupciones.c)
 * solo le dice cuándo es el próximo cambio y va moviendo el ángulo de a 1°
 * cada 20 ms, para que la ventana abra suave como en el Arduino.
 *
 * No usamos el PWM porque a 8 MHz lo más lento que da son unos 488 Hz, y el
 * servo necesita 50 Hz.
 */
#ifndef SERVO_H
#define SERVO_H

#include "config.h"

#define SERVO_PERIODO     40000u    ///< 20 ms en cuentas del Timer1 (0,5 µs cada una)

/**
 * @brief Pasa un ángulo a cuentas del Timer1.
 *
 * cuentas = 1088 + a × 20,6, o sea 544 µs a 0° y 2400 µs a 180°.
 * El 20,6 se arma con corrimientos (16 + 4 + 0,5 + 0,125) para no meter
 * multiplicaciones dentro de la interrupción.
 */
#define SERVO_TICKS(a)    ((uint16_t)(1088u + ((uint16_t)(a) << 4) + ((uint16_t)(a) << 2) \
                                      + ((uint16_t)(a) >> 1) + ((uint16_t)(a) >> 3)))
#define ANG_CERRADA       0         ///< Ángulo con la ventana cerrada
#define ANG_ABIERTA       90        ///< Ángulo con la ventana abierta

extern volatile uint8_t  servo_ang;     ///< Ángulo en el que va
extern volatile uint8_t  servo_obj;     ///< Ángulo al que tiene que llegar
extern volatile uint8_t  servo_activo;  ///< 1 mientras el CCP2 está mandando pulsos
extern volatile uint8_t  servo_reposo;  ///< Periodos que faltan antes de soltar el servo
extern volatile uint8_t  servo_alto;    ///< 1 si el pin está en alto en este momento
extern volatile uint16_t servo_ancho;   ///< Ancho del pulso actual, en cuentas
extern volatile uint16_t servo_next;    ///< Cuenta del Timer1 donde toca el próximo cambio

/** @brief Pone RC1 como salida y arranca el Timer1 contando libre. */
void servo_init(void);

/**
 * @brief Manda el servo a un ángulo.
 *
 * Si el servo estaba quieto, arranca los pulsos. Al llegar los sostiene
 * unos 300 ms y luego lo suelta.
 * @param ang Ángulo destino en grados (0 a 180).
 */
void servo_mover(uint8_t ang);

#endif
