/**
 * @file    dht11.c
 * @brief   Lectura del DHT11 a punta de tiempos.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Cómo habla el DHT11:
 * 1. El PIC baja la línea por lo menos 18 ms (nosotros dejamos 20) y la suelta.
 * 2. El sensor contesta con unos 80 µs en bajo y 80 µs en alto.
 * 3. Después manda 40 bits. Cada bit arranca con unos 50 µs en bajo; si luego
 *    queda en alto 26-28 µs es un 0, y si queda unos 70 µs es un 1.
 *
 * Para saber cuál fue, miramos la línea 35 µs después de que sube: si
 * sigue arriba es un 1. Los 5 bytes son humedad, decimal, temperatura,
 * decimal y checksum.
 *
 * Los 40 bits tardan unos 4 ms y se leen con las interrupciones apagadas,
 * si no los tiempos se dañan. Para no perder lo que llegue por Bluetooth en
 * ese rato, se va revisando RCIF a mano. Y no se lee mientras el servo se
 * mueve, porque el pulso del servo depende de la interrupción del CCP2.
 */
#include "dht11.h"
#include "servo.h"
#include "uart.h"

uint8_t dht_temp = 0;
uint8_t dht_hum = 0;

void dht11_init(void)
{
    DHT_TRIS = 1;                   // línea suelta; la sube el pull-up de 10 kΩ
}

/**
 * @brief  Espera a que la línea quede en un nivel.
 * @param  nivel 0 o 1, el que se está esperando.
 * @return 1 si llegó a ese nivel, 0 si se cansó de esperar (~1 ms).
 */
static uint8_t esperar(uint8_t nivel)
{
    uint8_t t = 0;
    while (DHT_PIN != nivel) {
        UART_RX_SONDEAR();
        if (++t == 0) return 0;
    }
    return 1;
}

uint8_t dht11_leer(void)
{
    uint8_t b[5] = {0, 0, 0, 0, 0};
    uint8_t i, j, ok = 1;

    if (servo_activo) return DHT_OCUPADO;

    // Pulso de arranque: 20 ms en bajo (aquí las interrupciones siguen prendidas)
    DHT_PIN = 0;
    DHT_TRIS = 0;
    __delay_ms(20);

    INTCONbits.GIE = 0;
    DHT_TRIS = 1;                   // se suelta la línea
    __delay_us(30);

    if (!esperar(0) || !esperar(1) || !esperar(0)) ok = 0;   // el sensor tiene que contestar

    for (i = 0; i < 5 && ok; i++) {
        for (j = 0; j < 8 && ok; j++) {
            if (!esperar(1)) { ok = 0; break; }
            __delay_us(35);
            b[i] <<= 1;
            if (DHT_PIN) {
                b[i] |= 1;
                if (!esperar(0)) ok = 0;
            }
        }
    }
    INTCONbits.GIE = 1;

    if (!ok) return DHT_ERROR;
    if ((uint8_t)(b[0] + b[1] + b[2] + b[3]) != b[4]) return DHT_ERROR;

    dht_hum  = b[0];
    dht_temp = b[2];
    return DHT_OK;
}
