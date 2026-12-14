/**
 * @file    bluetooth.h
 * @brief   Comandos que se mandan desde el celular por el HC-06 (9600 baudios, 8N1).
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * | Comando    | Qué hace                                  | Cuándo sirve |
 * |------------|-------------------------------------------|--------------|
 * | MANUAL     | Pasa a modo manual                        | Siempre      |
 * | AUTOMATICO | Vuelve al automático (también vale AUTO)  | Siempre      |
 * | DATOS      | Manda todos los datos del invernadero     | Siempre      |
 * | LED        | Prende o apaga el LED verde               | Solo manual  |
 * | VENTILADOR | Prende o apaga el ventilador              | Solo manual  |
 * | VENTANA    | Abre o cierra la ventana                  | Solo manual  |
 * | REGAR      | Prende la bomba 1 s                       | Solo manual  |
 *
 * Da igual si se escribe en mayúsculas o minúsculas. El comando se da por
 * terminado con Enter (CR o LF) o, si la app no manda fin de línea, cuando
 * pasan 200 ms sin que llegue nada.
 */
#ifndef BLUETOOTH_H
#define BLUETOOTH_H

#include "config.h"

/**
 * @brief  Saca lo que haya llegado y va armando el comando.
 * @return 1 cuando ya hay un comando completo, 0 si todavía no.
 */
uint8_t bt_procesar(void);

/** @brief Ejecuta el comando que se armó, contesta y deja la línea lista para el siguiente. */
void    bt_comando(void);

/** @brief Manda el reporte completo (respuesta al comando DATOS). */
void    bt_datos(void);

/** @brief Manda la lista de comandos que se pueden usar. */
void    bt_ayuda(void);

#endif
