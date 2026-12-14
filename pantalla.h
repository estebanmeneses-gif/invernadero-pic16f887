/**
 * @file    pantalla.h
 * @brief   Lo que se muestra en la LCD: la pantalla normal y los avisos cortos.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 */
#ifndef PANTALLA_H
#define PANTALLA_H

#include "config.h"

extern uint32_t notif_hasta;        ///< millis() hasta el que se deja el aviso
extern uint8_t  notif_activa;       ///< 1 mientras hay un aviso en pantalla

/**
 * @brief Pone un aviso de dos líneas por un rato.
 * @param l1     Texto de arriba.
 * @param l2     Texto de abajo.
 * @param dur_ms Cuánto tiempo se deja, en ms.
 */
void notif(const char *l1, const char *l2, uint16_t dur_ms);

/** @brief Dibuja la pantalla normal con los datos, si ya no hay un aviso puesto. */
void pantalla_reposo(void);

/** @brief Deja anotado que hay que reiniciar la LCD (se llama cuando suena un relé). */
void lcd_reiniciar(void);

/** @brief Si quedó anotado, reinicia la LCD y vuelve a dibujar lo que tenía. Va en el lazo principal. */
void lcd_atender_reinicio(void);

#endif
