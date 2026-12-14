/**
 * @file    servo.c
 * @brief   Arranque del servo (CCP2 en RC1, Timer1 contando libre cada 0,5 µs).
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 */
#include "servo.h"

volatile uint8_t  servo_ang = 0;
volatile uint8_t  servo_obj = 0;
volatile uint8_t  servo_activo = 0;
volatile uint8_t  servo_reposo = 0;
volatile uint8_t  servo_alto = 0;
volatile uint16_t servo_ancho = 1088;
volatile uint16_t servo_next = 0;

void servo_init(void)
{
    TRISCbits.TRISC1 = 0;
    CCP2CON = 0x00;
    T1CON = 0x01;                   // Timer1 prendido, Fosc/4, sin preescalador
}

void servo_mover(uint8_t ang)
{
    uint16_t t;
    INTCONbits.GIE = 0;
    servo_obj = ang;
    servo_reposo = 15;              // 15 periodos de 20 ms = 300 ms sosteniendo al llegar
    if (!servo_activo) {
        t = (uint16_t)(((uint16_t)TMR1H << 8) | TMR1L);
        servo_next = t + 1000u;
        servo_ancho = SERVO_TICKS(servo_ang);
        servo_alto = 0;
        CCPR2H = (uint8_t)(servo_next >> 8);
        CCPR2L = (uint8_t)servo_next;
        PIR2bits.CCP2IF = 0;
        CCP2CON = 0x08;             // en la próxima coincidencia sube el pin
        PIE2bits.CCP2IE = 1;
        servo_activo = 1;
    }
    INTCONbits.GIE = 1;
}
