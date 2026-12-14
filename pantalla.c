/**
 * @file    pantalla.c
 * @brief   Pantallas de la LCD 16x2.
 * @author  Esteban Camilo Meneses, Juan Esteban Burbano, Carlos Alberto Iter Garcés
 * @version 3.3
 * @date    2026-12-10
 *
 * La pantalla normal se ve así:
 * @verbatim
   T:25C HAire:60%      temperatura y humedad del aire (DHT11)
   S:55% Ag:OK AUTO     suelo, agua y modo
   @endverbatim
 */
#include "pantalla.h"
#include "lcd.h"
#include "texto.h"
#include "tiempo.h"
#include "sensores.h"
#include "control.h"

uint32_t notif_hasta = 0;
uint8_t  notif_activa = 0;

// El último aviso se guarda por si toca redibujarlo después de reiniciar la LCD
static const char *notif_l1 = 0;    ///< Línea de arriba del último aviso
static const char *notif_l2 = 0;    ///< Línea de abajo del último aviso
static uint8_t lcd_pend = 0;        ///< 1 = hay un reinicio de LCD pendiente

void notif(const char *l1, const char *l2, uint16_t dur_ms)
{
    notif_l1 = l1;
    notif_l2 = l2;
    lcd_linea(0, l1);
    lcd_linea(1, l2);
    notif_hasta = millis() + dur_ms;
    notif_activa = 1;
}

void pantalla_reposo(void)
{
    if (notif_activa && !vencido(notif_hasta)) return;
    notif_activa = 0;

    b_ini();
    if (dht_valido) {
        b_txt("T:"); b_num(temp); b_txt("C");
        b_pad(6);
        b_txt("HAire:"); b_num(hum_aire); b_chr('%');
    } else {
        b_txt("T:--C HAire:--%");
    }
    lcd_buffer(0);

    b_ini();
    b_txt("S:"); b_num(suelo); b_chr('%');
    b_pad(6);
    b_txt(agua_ok ? "Ag:OK" : "Ag:--");
    b_pad(12);
    b_txt(modo_auto ? "AUTO" : "MAN");
    lcd_buffer(1);
}

void lcd_reiniciar(void)
{
#if LCD_REINIT_TRAS_RELE
    lcd_pend = 1;
#endif
}

void lcd_atender_reinicio(void)
{
    if (!lcd_pend) return;
    lcd_pend = 0;
    __delay_ms(50);
    lcd_init();
    if (notif_activa && notif_l1 && !vencido(notif_hasta)) {
        lcd_linea(0, notif_l1);
        lcd_linea(1, notif_l2);
    } else {
        notif_activa = 0;
        pantalla_reposo();
    }
}
