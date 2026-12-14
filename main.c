/**
 * @file    main.c
 * @brief   Arranque del sistema y el lazo principal del invernadero.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Esto es el proyecto "invernadero.ino" de Arduino pasado al PIC16F887 y
 * partido en módulos. Se compila con MPLAB X y XC8.
 *
 * - Sensores: DHT11, fotorresistencia en divisor, HW-080 y nivel de agua.
 * - Actuadores: ventilador y bomba con relé, servo SG90 y LED verde.
 * - Interfaz: LCD 16x2 y Bluetooth HC-06 a 9600 baudios (8N1).
 *
 * El lazo principal no se queda esperando nada largo: solo mira las banderas
 * que van dejando las interrupciones y hace lo que toque.
 */
#include "config.h"
#include "tiempo.h"
#include "lcd.h"
#include "uart.h"
#include "adc.h"
#include "dht11.h"
#include "sensores.h"
#include "pwm.h"
#include "servo.h"
#include "pantalla.h"
#include "actuadores.h"
#include "control.h"
#include "bluetooth.h"

/**
 * @brief Deja listos el oscilador, los puertos y todos los módulos.
 *
 * Los relés se apagan de primero para que no alcancen a sonar al prender.
 * Las interrupciones se habilitan de últimas, cuando todo ya está configurado.
 */
static void sistema_init(void)
{
    OSCCON = 0x71;                  // reloj interno a 8 MHz

    actuadores_init();              // relés apagados de una

    PORTA = 0x00;
    TRISA = 0x0F;                   // RA0 el DHT11, RA1..RA3 analógicos, RA4 salida
    PORTB = 0x00;
    TRISB = 0x00;                   // PORTB no se usa, lo dejamos en bajo
    PORTD = 0x00;
    TRISD = 0x00;                   // la LCD
    PORTE = 0x00;
    TRISE = 0x00;
    TRISCbits.TRISC4 = 0;           // RC4 y RC5 no se usan, como salidas
    TRISCbits.TRISC5 = 0;

    adc_init();
    dht11_init();
    tiempo_init();
    servo_init();
    pwm_init();
    uart_init();

    INTCONbits.PEIE = 1;
    INTCONbits.GIE  = 1;
}

/**
 * @brief Programa principal.
 *
 * Saluda por la LCD y el Bluetooth, cierra la ventana, hace una primera
 * lectura y se queda en el lazo atendiendo:
 * 1. los comandos que llegan por Bluetooth,
 * 2. el final del riego,
 * 3. el reinicio de la LCD si algún relé la desacomodó,
 * 4. la lectura de sensores cada 500 ms,
 * 5. el control automático cada 2 s.
 */
void main(void)
{
    sistema_init();
    lcd_init();
    notif("Invernadero OK", "Iniciando...", 1500);
    uart_txt("\r\nInvernadero PIC16F887 listo (Bluetooth 9600 baudios)\r\n");
    servo_mover(ANG_CERRADA);       // arrancamos con la ventana cerrada
    __delay_ms(1000);               // el DHT11 pide 1 s después de prender
    sensores_leer();

    while (1) {
        if (bt_procesar()) bt_comando();
        control_bomba();
        lcd_atender_reinicio();

        if (bandera_sensores) {     // la pone el Timer0 cada 500 ms
            bandera_sensores = 0;
            sensores_leer();
            pantalla_reposo();
        }
        if (bandera_auto) {         // la pone el Timer0 cada 2 s
            bandera_auto = 0;
            if (modo_auto) control_auto();
        }
    }
}
