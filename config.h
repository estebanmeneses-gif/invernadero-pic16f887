/**
 * @file    config.h
 * @brief   Aquí está todo lo que uno quisiera cambiar sin meterse al resto
 *          del código: el reloj, qué va en cada pin y los umbrales.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Así quedaron los pines en la protoboard:
 *
 * | Pin       | Va a                                         |
 * |-----------|----------------------------------------------|
 * | RA0       | DHT11, dato (con pull-up de 10 kΩ)           |
 * | RA1/AN1   | Divisor de la fotorresistencia               |
 * | RA2/AN2   | Salida AO del HW-080 (humedad del suelo)     |
 * | RA3/AN3   | Señal S del sensor de nivel de agua          |
 * | RA4       | Alimenta el sensor de agua solo al medir     |
 * | RC0       | Relé del ventilador (se activa con 0)        |
 * | RC1/CCP2  | Servo SG90 de la ventana                     |
 * | RC2/CCP1  | LED verde con 220 Ω, por PWM                 |
 * | RC3       | Relé de la bomba (se activa con 0)           |
 * | RC6/TX    | RXD del HC-06, pasando por el divisor 1k/2k  |
 * | RC7/RX    | TXD del HC-06                                |
 * | RD0, RD1  | RS y E de la LCD                             |
 * | RD4..RD7  | D4..D7 de la LCD                             |
 *
 * El Bluetooth va a 9600 baudios, 8 bits, sin paridad y 1 bit de parada (8N1).
 */
#ifndef CONFIG_H
#define CONFIG_H

#define _XTAL_FREQ 8000000UL        ///< Oscilador interno a 8 MHz, o sea Fcy = 2 MHz. Lo piden las __delay

#include <xc.h>
#include <stdint.h>

/** @name Umbrales del modo automático
 *  Si se quiere que el invernadero reaccione distinto, se cambian acá y se vuelve a grabar.
 *  @{ */
#define TEMP_MAX          30        ///< °C. Si pasa de aquí se prende el ventilador y se abre la ventana
#define TEMP_FRIO         10        ///< °C. Si baja de aquí se prende el LED para calentar (como en el Arduino)
#define SUELO_MIN         60        ///< %. Si el suelo está más seco que esto, toca regar
#define LUZ_MIN_ADC       300       ///< Lectura del ADC de la LDR. Menos que esto es que está oscuro y se prende el LED
#define AGUA_MIN_ADC      150       ///< Lectura del sensor de agua. Menos que esto es que el tanque está vacío
#define RIEGO_MS          1000      ///< Cuánto dura cada riego en ms (sirve igual en auto y en manual)
#define RIEGO_ESPERA_MS   20000UL   ///< Lo mínimo que se espera entre dos riegos automáticos, en ms
#define LED_BRILLO        1023      ///< Qué tan duro prende el LED (0 a 1023 del PWM del CCP1)
/** @} */

/** @name Bluetooth
 *  @{ */
#define BT_RETARDO_MS     300       ///< Pausa en ms antes de contestar un comando, para que el celular alcance a escuchar
/** @} */

/** @name Actuadores
 *  @{ */
#define RELE_VENT    PORTCbits.RC0  ///< Pin del relé del ventilador
#define RELE_BOMBA   PORTCbits.RC3  ///< Pin del relé de la bomba
#define RELE_ON      0              ///< El módulo de relés funciona al revés: con 0 se activa
#define RELE_OFF     1              ///< ...y con 1 se apaga
/** @} */

/** @name Sensores
 *  @{ */
#define DHT_PIN      PORTAbits.RA0  ///< Línea de datos del DHT11
#define DHT_TRIS     TRISAbits.TRISA0 ///< Dirección del pin del DHT11 (1 = suelta la línea)
#define AGUA_PWR     PORTAbits.RA4  ///< Pin que le da corriente al sensor de agua
#define CH_LUZ       1              ///< Canal del ADC de la fotorresistencia
#define CH_SUELO     2              ///< Canal del ADC del HW-080
#define CH_AGUA      3              ///< Canal del ADC del sensor de agua
/** @} */

/** @name LCD
 *  @{ */
#define LCD_RS       PORTDbits.RD0  ///< RS de la LCD (0 = comando, 1 = dato)
#define LCD_EN       PORTDbits.RD1  ///< E de la LCD (el pulso que hace que lea)

/// Si está en 1, la LCD se vuelve a iniciar después de que suena un relé,
/// porque el pico del motor a veces la deja mostrando cosas raras.
#define LCD_REINIT_TRAS_RELE  1
/** @} */

#endif
