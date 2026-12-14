/**
 * @file    pwm.c
 * @brief   PWM del CCP1 (pin RC2) usando el Timer2.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Las cuentas:
 * - F_PWM = Fosc / (4 × (PR2 + 1) × presc) = 8 MHz / (4 × 256 × 4) ≈ 1953 Hz.
 * - Resolución = log2(4 × (PR2 + 1)) = 10 bits, o sea de 0 a 1023.
 *
 * Los 8 bits altos del ciclo van en CCPR1L y los 2 bajos en CCP1CON<5:4>.
 */
#include "pwm.h"

uint16_t led_duty = 0;

void pwm_init(void)
{
    TRISCbits.TRISC2 = 0;
    PR2 = 255;
    CCPR1L = 0;
    CCP1CON = 0x0C;                 // PWM sencillo por P1A
    T2CON = 0x05;                   // Timer2 prendido con preescalador 1:4
}

void pwm_set(uint16_t duty)
{
    if (duty > 1023) duty = 1023;
    led_duty = duty;
    CCPR1L = (uint8_t)(duty >> 2);
    CCP1CON = (uint8_t)((CCP1CON & 0xCF) | ((duty & 0x03) << 4));
}
