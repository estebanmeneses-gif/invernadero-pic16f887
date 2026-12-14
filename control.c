/**
 * @file    control.c
 * @brief   Las reglas del modo automático.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Cada 2 s el Timer0 levanta bandera_auto y el lazo principal llama a
 * control_auto(), que decide con lo último que se leyó:
 * - Más de 30 °C: ventilador prendido y ventana abierta. Si no, todo al revés.
 * - Poca luz (o menos de 10 °C): LED prendido. Si no, apagado.
 * - Suelo por debajo de 60 % y con agua: riega 1 s (la bomba la apaga el
 *   Timer0). Entre riego y riego espera 20 s, para darle tiempo al agua de
 *   llegar a la sonda y no regar de más.
 */
#include "control.h"
#include "tiempo.h"
#include "sensores.h"
#include "actuadores.h"
#include "pantalla.h"

uint8_t modo_auto = 1;

void control_auto(void)
{
    // ---- Luz ----
    if (luz_raw < LUZ_MIN_ADC || (dht_valido && temp < TEMP_FRIO)) lampara(1);
    else                                                          lampara(0);

    // ---- Riego ----
    if (suelo < SUELO_MIN && agua_ok && !regando &&
        (millis() - ult_riego) >= RIEGO_ESPERA_MS) {
        iniciar_riego(RIEGO_MS);
    }

    // ---- Temperatura (solo si el DHT11 está leyendo bien) ----
    if (!dht_valido) return;
    if (temp > TEMP_MAX) {
        ventilador(1);
        if (!ventana_ab) { ventana(1); notif("Auto: Calor", "Abriendo Ventana", 2000); }
    } else {
        ventilador(0);
        if (ventana_ab) { ventana(0); notif("Auto: Clima OK", "Cerrando Ventana", 2000); }
    }
}
