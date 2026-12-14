/**
 * @file    uart.h
 * @brief   EUSART a 9600 baudios (8N1) para hablar con el HC-06.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Lo que llega se recibe por interrupción (ver interrupciones.c) y se va
 * guardando en un buffer circular, así no se pierden letras mientras el
 * programa está ocupado con la LCD o los sensores.
 */
#ifndef UART_H
#define UART_H

#include "config.h"

#define UART_BAUDIOS 9600           ///< Velocidad del puerto (la de fábrica del HC-06)
#define RX_TAM 32                   ///< Tamaño del buffer; tiene que ser potencia de 2 para usar el & en vez de %

extern volatile char    rx_buf[RX_TAM]; ///< Buffer circular de recepción
extern volatile uint8_t rx_head;    ///< Dónde escribe la interrupción
extern volatile uint8_t rx_tail;    ///< Dónde lee el programa principal

/**
 * @brief Mete al buffer el byte que acaba de llegar.
 *
 * Es macro y no función para no gastar pila en la interrupción. También la
 * usa la lectura del DHT11, que pasa unos 4 ms con las interrupciones
 * apagadas. Si hubo desbordamiento (OERR) se reinicia el receptor con CREN.
 * Si el buffer está lleno, el byte se bota.
 */
#define UART_RX_GUARDAR()  do {                                         \
        if (RCSTAbits.OERR) { RCSTAbits.CREN = 0; RCSTAbits.CREN = 1; } \
        { char c_ = RCREG;                                              \
          uint8_t s_ = (uint8_t)((rx_head + 1) & (RX_TAM - 1));         \
          if (s_ != rx_tail) { rx_buf[rx_head] = c_; rx_head = s_; } }  \
    } while (0)

/** @brief Si llegó algo (RCIF en 1), lo guarda. Para usar con las interrupciones apagadas. */
#define UART_RX_SONDEAR()  do { if (PIR1bits.RCIF) UART_RX_GUARDAR(); } while (0)

/** @brief Configura el EUSART a 9600 baudios y prende la interrupción de recepción. */
void    uart_init(void);

/**
 * @brief Manda un carácter (espera a que el registro de transmisión esté libre).
 * @param c Carácter a mandar.
 */
void    uart_chr(char c);

/**
 * @brief Manda una cadena completa.
 * @param s Cadena terminada en 0.
 */
void    uart_txt(const char *s);

/** @brief Manda lo que haya en buf (ver texto.h) y un salto de línea "\r\n". */
void    uart_buffer(void);

/**
 * @brief  Saca un byte del buffer de recepción, si hay.
 * @param  c Dónde se guarda el byte leído.
 * @return 1 si había algo, 0 si el buffer estaba vacío.
 */
uint8_t uart_leer(char *c);

#endif
