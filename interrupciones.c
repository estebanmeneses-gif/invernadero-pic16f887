/**
 * @file    interrupciones.c
 * @brief   La única rutina de interrupción del programa.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * El PIC16F887 tiene un solo vector de interrupción (0x0004), así que todas
 * caen aquí y se revisan en este orden, que es la "prioridad" que les dimos:
 *
 * 1. **CCP2:** genera el pulso del servo. Va primero porque es la que más
 *    sufre si se demora.
 * 2. **TMR0:** el tick de 1 ms. Cuenta el tiempo, levanta las banderas de
 *    sensores (500 ms) y del modo auto (2 s) y apaga la bomba cuando se
 *    cumple el riego.
 * 3. **RCIF:** llegó un byte del HC-06 y se mete al buffer circular.
 *
 * Adentro no se llama ninguna función (todo es código directo o macros),
 * porque la pila del PIC es de solo 8 niveles y no queremos gastarla aquí.
 */
#include "config.h"
#include "tiempo.h"
#include "servo.h"
#include "uart.h"
#include "actuadores.h"

static uint16_t cont_sensores = 0;  ///< Cuenta ms hasta llegar a 500
static uint16_t cont_auto = 0;      ///< Cuenta ms hasta llegar a 2000

/**
 * @brief Rutina de servicio de interrupciones (ISR).
 *
 * Cada bandera se mira junto con su bit de habilitación, para no atender
 * una interrupción que está apagada (por ejemplo el CCP2 con el servo quieto).
 */
void __interrupt() isr(void)
{
    // ---- CCP2: el servo (va primero porque es la más delicada con el tiempo) ----
    if (PIE2bits.CCP2IE && PIR2bits.CCP2IF) {
        PIR2bits.CCP2IF = 0;
        if (servo_alto == 0) {
            // El pin acaba de subir, entonces se programa cuándo baja
            servo_next += servo_ancho;
            CCPR2H = (uint8_t)(servo_next >> 8);
            CCPR2L = (uint8_t)servo_next;
            CCP2CON = 0x09;             // comparación: baja el pin cuando coincida
            servo_alto = 1;
        } else {
            // El pin acaba de bajar, entonces se programa la siguiente subida
            servo_next += (uint16_t)(SERVO_PERIODO - servo_ancho);
            servo_alto = 0;
            if (servo_ang < servo_obj)      servo_ang++;
            else if (servo_ang > servo_obj) servo_ang--;
            else if (servo_reposo)          servo_reposo--;

            if (servo_ang == servo_obj && servo_reposo == 0) {
                CCP2CON = 0x00;         // se "suelta" el servo: pin en 0 y deja de vibrar
                PIE2bits.CCP2IE = 0;
                servo_activo = 0;
            } else {
                servo_ancho = SERVO_TICKS(servo_ang);
                CCPR2H = (uint8_t)(servo_next >> 8);
                CCPR2L = (uint8_t)servo_next;
                CCP2CON = 0x08;         // comparación: sube el pin cuando coincida
            }
        }
    }

    // ---- Timer0: pasó 1 ms ----
    if (INTCONbits.T0IE && INTCONbits.T0IF) {
        INTCONbits.T0IF = 0;
        TMR0 += 6;
        ms_ticks++;

        if (++cont_sensores >= PERIODO_SENSORES_MS) { cont_sensores = 0; bandera_sensores = 1; }
        if (++cont_auto >= PERIODO_AUTO_MS)         { cont_auto = 0;     bandera_auto = 1; }

        // Riego: la bomba se apaga aquí mismo, justo cuando se cumple el tiempo
        if (riego_ms) {
            if (--riego_ms == 0) {
                RELE_BOMBA = RELE_OFF;
                riego_terminado = 1;
            }
        }
    }

    // ---- EUSART: llegó algo del HC-06 ----
    if (PIE1bits.RCIE && PIR1bits.RCIF) {
        UART_RX_GUARDAR();              // al leer RCREG la bandera RCIF se limpia sola
    }
}
