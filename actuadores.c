/**
 * @file    actuadores.c
 * @brief   Prender y apagar los actuadores.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Cada vez que algo cambia de estado se avisa también por Bluetooth, así en
 * el celular se ve qué está haciendo el invernadero.
 */
#include "actuadores.h"
#include "tiempo.h"
#include "pantalla.h"
#include "sensores.h"
#include "servo.h"
#include "pwm.h"
#include "uart.h"
#include "control.h"

uint8_t  led_on = 0;
uint8_t  vent_on = 0;
uint8_t  ventana_ab = 0;
uint8_t  regando = 0;
uint32_t ult_riego = 0;
volatile uint16_t riego_ms = 0;
volatile uint8_t  riego_terminado = 0;

void actuadores_init(void)
{
    // Los relés se apagan ANTES de poner los pines como salida (funcionan al revés).
    // Toca escribir PORTC entero: si se hace bit por bit (bsf/bcf), el PIC lee el
    // puerto completo, RC0 todavía como entrada se lee en 0 y el ventilador
    // termina prendido. Esto lo encontramos en el simulador.
    PORTC = 0x09;                   // RC0 y RC3 en 1, lo demás en 0
    TRISCbits.TRISC0 = 0;
    TRISCbits.TRISC3 = 0;
}

void lampara(uint8_t on)
{
    if (on == led_on) return;
    led_on = on;
    pwm_set(on ? LED_BRILLO : 0);
    uart_txt(on ? "LED: ON\r\n" : "LED: OFF\r\n");
}

void ventilador(uint8_t on)
{
    if (on == vent_on) return;
    vent_on = on;
    RELE_VENT = on ? RELE_ON : RELE_OFF;
    uart_txt(on ? "Ventilador: ON\r\n" : "Ventilador: OFF\r\n");
    lcd_reiniciar();
}

void ventana(uint8_t abrir)
{
    if (abrir == ventana_ab) return;
    ventana_ab = abrir;
    servo_mover(abrir ? ANG_ABIERTA : ANG_CERRADA);
    uart_txt(abrir ? "Ventana: ABIERTA\r\n" : "Ventana: CERRADA\r\n");
}

uint8_t iniciar_riego(uint16_t dur_ms)
{
    if (regando) return 0;
    if (!agua_ok) {
        notif("RIEGO", "Sin agua!", 1000);
        uart_txt("Riego cancelado: nivel de agua insuficiente\r\n");
        return 0;
    }
    regando = 1;
    riego_terminado = 0;
    INTCONbits.GIE = 0;
    riego_ms = dur_ms;              // de aquí en adelante la cuenta la lleva el Timer0
    RELE_BOMBA = RELE_ON;
    INTCONbits.GIE = 1;
    notif(modo_auto ? "Auto: Regando" : "REGANDO", "Bomba ON", dur_ms);
    uart_txt("Bomba: ON (1 s)\r\n");
    return 1;
}

void control_bomba(void)
{
    if (regando && !agua_ok) {      // por si el tanque se vacía a mitad del riego
        INTCONbits.GIE = 0;
        riego_ms = 0;
        RELE_BOMBA = RELE_OFF;
        riego_terminado = 1;
        INTCONbits.GIE = 1;
    }
    if (riego_terminado) {
        riego_terminado = 0;
        regando = 0;
        ult_riego = millis();
        uart_txt("Bomba: OFF\r\n");
        lcd_reiniciar();
    }
}
