/**
 * @file    config_bits.c
 * @brief   Los bits de configuración del PIC16F887 (la "palabra de configuración").
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Esto no es código que se ejecute: el compilador lo graba en una zona
 * especial de la memoria y el PIC lo lee apenas se prende, antes de arrancar
 * el programa. Por eso no puede ir en config.h (ese se incluye en muchos .c y
 * los pragma quedarían repetidos). Tiene que estar en un solo archivo.
 */
#pragma config FOSC = INTRC_NOCLKOUT   // reloj interno; RA6 y RA7 quedan como pines normales
#pragma config WDTE = OFF              // sin perro guardián, no lo usamos
#pragma config PWRTE = ON              // espera unos 72 ms al prender para que la fuente se estabilice
#pragma config MCLRE = ON              // el pin 1 funciona como reset
#pragma config CP = OFF                // sin protección de código
#pragma config CPD = OFF               // sin protección de la EEPROM
#pragma config BOREN = ON              // se reinicia si el voltaje cae mucho
#pragma config IESO = OFF
#pragma config FCMEN = OFF
#pragma config LVP = OFF               // sin programación en bajo voltaje, así RB3 queda como pin normal
#pragma config BOR4V = BOR40V          // el reinicio por bajo voltaje salta en 4 V
#pragma config WRT = OFF               // la memoria de programa no se puede escribir desde el código

#include <xc.h>
