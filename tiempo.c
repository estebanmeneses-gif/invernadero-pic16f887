/**
 * @file    tiempo.c
 * @brief   Timer0 configurado como base de tiempo de 1 ms.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Las cuentas: Fcy = 8 MHz / 4 = 2 MHz y con el preescalador en 1:8 cada
 * cuenta del Timer0 dura 4 µs. Si arranca en 6, le faltan 250 cuentas para
 * desbordarse: 250 × 4 µs = 1 ms.
 */
#include "tiempo.h"

volatile uint32_t ms_ticks = 0;
volatile uint8_t  bandera_sensores = 0;
volatile uint8_t  bandera_auto = 0;

void tiempo_init(void)
{
    OPTION_REG &= 0xC0;             // se dejan quietos nRBPU e INTEDG
    OPTION_REG |= 0x02;             // Timer0 con el reloj interno y preescalador 1:8
    TMR0 = 6;
    INTCONbits.T0IF = 0;
    INTCONbits.T0IE = 1;
}

uint32_t millis(void)
{
    uint32_t t;
    uint8_t gie = INTCONbits.GIE;
    INTCONbits.GIE = 0;             // ms_ticks es de 32 bits: que no cambie a la mitad de leerlo
    t = ms_ticks;
    INTCONbits.GIE = gie;
    return t;
}

uint8_t vencido(uint32_t instante)
{
    return (int32_t)(millis() - instante) >= 0;
}
