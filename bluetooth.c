/**
 * @file    bluetooth.c
 * @brief   Arma los comandos que llegan por el HC-06, los ejecuta y contesta.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 */
#include "bluetooth.h"
#include "uart.h"
#include "texto.h"
#include "tiempo.h"
#include "sensores.h"
#include "actuadores.h"
#include "pantalla.h"
#include "control.h"

#define LINEA_MAX       16          ///< Letras máximas de un comando
#define FIN_POR_PAUSA   200         ///< ms sin recibir nada = el comando ya terminó

/// Donde se arma el comando. Lleva +1 para el 0 que marca el final de la cadena.
static char     linea[LINEA_MAX + 1];
static uint8_t  lin_len = 0;        ///< Cuántas letras lleva el comando
static uint32_t t_ultimo = 0;       ///< millis() de la última letra que llegó

/**
 * @brief  Compara el comando recibido con una palabra.
 * @param  s Palabra con la que se compara (en mayúsculas).
 * @return 1 si son iguales, 0 si no.
 */
static uint8_t es(const char *s)
{
    uint8_t i = 0;
    while (s[i]) {
        if (linea[i] != s[i]) return 0;
        i++;
    }
    return linea[i] == 0;
}

uint8_t bt_procesar(void)
{
    char c;
    while (uart_leer(&c)) {
        t_ultimo = millis();
        if (c == '\r' || c == '\n') {
            if (lin_len) { linea[lin_len] = 0; return 1; }
        } else if (c > ' ' && c < 127 && lin_len < LINEA_MAX) {
            if (c >= 'a' && c <= 'z') c = (char)(c - 32);
            linea[lin_len++] = c;
        }
    }
    // Si la app no manda Enter, el comando se cierra cuando pasa un rato sin llegar nada
    if (lin_len && (millis() - t_ultimo) >= FIN_POR_PAUSA) {
        linea[lin_len] = 0;
        return 1;
    }
    return 0;
}

void bt_ayuda(void)
{
    uart_txt("Comandos: MANUAL, AUTOMATICO, DATOS");
    uart_txt(" | en manual: LED, VENTILADOR, VENTANA, REGAR\r\n");
}

/**
 * @brief Manda una línea del tipo "Nombre: valor" según un estado.
 * @param nombre Texto del inicio, por ejemplo "LED: ".
 * @param on     El estado que se está mostrando.
 * @param si     Lo que se escribe si on vale 1.
 * @param no     Lo que se escribe si on vale 0.
 */
static void linea_estado(const char *nombre, uint8_t on, const char *si, const char *no)
{
    b_ini();
    b_txt(nombre);
    b_txt(on ? si : no);
    uart_buffer();
}

void bt_datos(void)
{
    uart_txt("\r\n--- Datos del invernadero ---\r\n");
    linea_estado("Modo: ", modo_auto, "AUTOMATICO", "MANUAL");

    b_ini(); b_txt("Temperatura: ");
    if (dht_valido) { b_num(temp); b_txt(" C"); } else b_txt("sin lectura del DHT11");
    uart_buffer();

    b_ini(); b_txt("Humedad del aire: ");
    if (dht_valido) { b_num(hum_aire); b_txt(" %"); } else b_txt("--");
    uart_buffer();

    b_ini(); b_txt("Luz: "); b_num(luz); b_txt(" % (ADC "); b_num(luz_raw);
    b_txt(luz_raw < LUZ_MIN_ADC ? ", poca luz)" : ")");
    uart_buffer();

    b_ini(); b_txt("Humedad del suelo: "); b_num(suelo); b_txt(" %");
    uart_buffer();

    b_ini(); b_txt("Nivel de agua: "); b_txt(agua_ok ? "suficiente" : "insuficiente");
    b_txt(" (ADC "); b_num(agua_raw); b_chr(')');
    uart_buffer();

    linea_estado("LED: ", led_on, "ON", "OFF");
    linea_estado("Ventilador: ", vent_on, "ON", "OFF");
    linea_estado("Ventana: ", ventana_ab, "ABIERTA", "CERRADA");
    linea_estado("Bomba: ", regando, "ON", "OFF");
    uart_txt("-----------------------------\r\n");
}

void bt_comando(void)
{
    lin_len = 0;                    // la línea queda libre para el próximo comando

    // Pausa antes de contestar, para que la app del celular alcance a pasar de
    // mandar a escuchar. Mientras tanto las interrupciones siguen andando: el
    // Timer0 sigue contando y lo que llegue por el UART se sigue guardando.
    __delay_ms(BT_RETARDO_MS);

    if (es("MANUAL")) {
        modo_auto = 0;
        notif("Modo manual", "ACTIVADO", 1500);
        uart_txt("Modo MANUAL activado\r\n");
        bt_ayuda();
    } else if (es("AUTOMATICO") || es("AUTO")) {
        modo_auto = 1;
        bandera_auto = 1;           // que el control actúe de una vez, sin esperar los 2 s
        notif("Modo automatico", "ACTIVADO", 1500);
        uart_txt("Modo AUTOMATICO activado\r\n");
    } else if (es("DATOS")) {
        bt_datos();
    } else if (es("LED") || es("VENTILADOR") || es("VENTANA") || es("REGAR")) {
        if (modo_auto) {
            notif("Active el modo", "manual", 1500);
            uart_txt("Error: el sistema esta en modo automatico. Envie MANUAL primero\r\n");
        } else if (es("LED")) {
            lampara(!led_on);
            notif("LED", led_on ? "LED ON" : "LED OFF", 1000);
        } else if (es("VENTILADOR")) {
            ventilador(!vent_on);
            notif("VENTILADOR", vent_on ? "VENTILADOR ON" : "VENTILADOR OFF", 1000);
        } else if (es("VENTANA")) {
            ventana(!ventana_ab);
            notif("VENTANA", ventana_ab ? "ABRIENDO" : "CERRANDO", 1500);
        } else {
            if (regando) uart_txt("La bomba ya esta encendida\r\n");
            else iniciar_riego(RIEGO_MS);
        }
    } else {
        b_ini(); b_txt("Comando no reconocido: "); b_txt(linea);
        uart_buffer();
        bt_ayuda();
    }
}
