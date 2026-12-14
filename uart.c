/**
 * @file    uart.c
 * @brief   EUSART en RC6 (TX) y RC7 (RX).
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * Con BRGH = 1 y BRG16 = 1 la fórmula es Baud = Fosc / (4 × (SPBRG + 1)).
 * Con SPBRG = 207: 8 MHz / (4 × 208) = 9615 baudios, un error de 0,16 %,
 * que está bien (el UART aguanta hasta más o menos 2 %).
 */
#include "uart.h"
#include "texto.h"

volatile char    rx_buf[RX_TAM];
volatile uint8_t rx_head = 0;
volatile uint8_t rx_tail = 0;

void uart_init(void)
{
    TRISCbits.TRISC6 = 0;
    TRISCbits.TRISC7 = 1;
    BAUDCTLbits.BRG16 = 1;
    TXSTA  = 0x24;                  // transmisor prendido, alta velocidad, modo asíncrono
    SPBRGH = 0;
    SPBRG  = 207;
    RCSTA  = 0x90;                  // puerto serie activo y recepción continua
    PIE1bits.RCIE = 1;              // que avise por interrupción cuando llegue algo
}

void uart_chr(char c)
{
    while (!PIR1bits.TXIF);
    TXREG = c;
}

void uart_txt(const char *s)
{
    while (*s) uart_chr(*s++);
}

void uart_buffer(void)
{
    uint8_t i;
    for (i = 0; i < bpos; i++) uart_chr(buf[i]);
    uart_chr('\r');
    uart_chr('\n');
}

uint8_t uart_leer(char *c)
{
    if (rx_tail == rx_head) return 0;
    *c = rx_buf[rx_tail];
    rx_tail = (uint8_t)((rx_tail + 1) & (RX_TAM - 1));
    return 1;
}
