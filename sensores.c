/**
 * @file    sensores.c
 * @brief   Lectura y conversión de los sensores.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * - **DHT11:** temperatura y humedad del aire. Se lee cada 2 s porque más
 *   rápido de 1 vez por segundo no responde.
 * - **Fotorresistencia:** va en divisor (LDR a +5 V y 10 kΩ a GND), así que
 *   con más luz sube el voltaje. Por debajo de LUZ_MIN_ADC es que está
 *   oscuro, igual que en el Arduino.
 * - **HW-080:** 1023 es tierra seca (0 %) y 300 es tierra mojada (100 %).
 *   Esos valores los sacamos de la calibración que se hizo con el Arduino.
 * - **Nivel de agua:** solo se le da corriente (por RA4) en el momento de
 *   medir, para que las pistas no se corroan tan rápido.
 */
#include "sensores.h"
#include "adc.h"
#include "dht11.h"

uint8_t  temp = 0;
uint8_t  hum_aire = 0;
uint8_t  dht_valido = 0;
uint16_t luz_raw = 0;
uint8_t  luz = 0;
uint16_t suelo_raw = 0;
uint8_t  suelo = 0;
uint16_t agua_raw = 0;
uint8_t  agua_ok = 0;

static uint8_t turno_dht = 0;       ///< Va de 0 a 3; cuando está en 0 se lee el DHT11
static uint8_t fallos_dht = 0;      ///< Cuántas veces seguidas ha fallado el DHT11

void sensores_leer(void)
{
    // ---- DHT11 (1 de cada 4 llamadas, o sea cada 2 s) ----
    if (turno_dht == 0) {
        uint8_t r = dht11_leer();
        if (r == DHT_OK) {
            temp = dht_temp;
            hum_aire = dht_hum;
            dht_valido = 1;
            fallos_dht = 0;
        } else if (r == DHT_ERROR) {
            if (++fallos_dht >= 3) { dht_valido = 0; fallos_dht = 3; }
        }
        if (r == DHT_OCUPADO) turno_dht = 3;   // así vuelve a intentar en la siguiente vuelta
    }
    if (++turno_dht >= 4) turno_dht = 0;

    // ---- Fotorresistencia ----
    luz_raw = adc_prom(CH_LUZ);
    luz = (uint8_t)(((uint32_t)luz_raw * 100u) / 1023u);

    // ---- Humedad del suelo (HW-080) ----
    suelo_raw = adc_prom(CH_SUELO);
    if (suelo_raw <= 300)       suelo = 100;
    else if (suelo_raw >= 1023) suelo = 0;
    else                        suelo = (uint8_t)(((uint32_t)(1023u - suelo_raw) * 100u) / 723u);

    // ---- Nivel de agua ----
    AGUA_PWR = 1;
    __delay_ms(10);
    agua_raw = adc_leer(CH_AGUA);
    AGUA_PWR = 0;
    if (agua_raw < AGUA_MIN_ADC) agua_raw = 0;
    agua_ok = (agua_raw != 0);
}
