/**
 * @file    adc.c
 * @brief   ADC justificado a la derecha con reloj Fosc/32.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Con Fosc/32 cada TAD dura 32 / 8 MHz = 4 µs, que está dentro de lo que
 * pide la hoja de datos (mínimo 1,6 µs). Con 5 V de referencia cada paso
 * del ADC son 5 / 1024 ≈ 4,88 mV.
 */
#include "adc.h"

void adc_init(void)
{
    ANSEL  = 0x0E;                  // AN1..AN3 analógicos; RA0 queda digital para el DHT11
    ANSELH = 0x00;                  // todo PORTB digital
    ADCON1 = 0x80;                  // resultado a la derecha, referencias VDD y VSS
    ADCON0 = 0x81;                  // reloj Fosc/32 y ADC prendido
}

uint16_t adc_leer(uint8_t canal)
{
    ADCON0 = (uint8_t)(0x81 | (canal << 2));
    __delay_us(20);                 // tiempo para que el condensador interno se cargue
    ADCON0bits.GO_nDONE = 1;
    while (ADCON0bits.GO_nDONE);
    return (uint16_t)(((uint16_t)ADRESH << 8) | ADRESL);
}

uint16_t adc_prom(uint8_t canal)
{
    uint16_t s = 0;
    uint8_t i;
    for (i = 0; i < 8; i++) s += adc_leer(canal);
    return s >> 3;                  // dividir entre 8 es correr 3 bits
}
