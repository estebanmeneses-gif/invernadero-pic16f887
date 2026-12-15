# 🌱 Invernadero automatizado con PIC16F887

![PIC16F887](https://img.shields.io/badge/MCU-PIC16F887-blue)
![Lenguaje](https://img.shields.io/badge/lenguaje-C%20(XC8%20v3.10)-informational)
![IDE](https://img.shields.io/badge/IDE-MPLAB%20X%20v6.35-red)
![Versión](https://img.shields.io/badge/firmware-v3.3-brightgreen)
![Bluetooth](https://img.shields.io/badge/Bluetooth-HC--06%209600%20baud-blueviolet)

Invernadero a escala controlado por un **PIC16F887**, hecho para el laboratorio final de Microcontroladores.

El sistema mide **temperatura, humedad del aire, luz, humedad del suelo y nivel de agua**. Con esas lecturas maneja un **ventilador**, una **ventana con servo**, un **LED** y una **bomba de riego**. Muestra los datos en una LCD 16x2 y se puede vigilar o manejar desde el celular por **Bluetooth**.

**Integrantes:** Esteban Camilo Meneses · Juan Esteban Burbano · Carlos Alberto Iter Garcés

📄 **Reporte técnico:** [docs/Reporte_tecnico_Invernadero_PIC16F887.pdf](docs/Reporte_tecnico_Invernadero_PIC16F887.pdf)

---

## Contenido

- [Características](#características)
- [Montaje](#montaje)
- [Conexiones](#conexiones)
- [Funcionamiento](#funcionamiento)
- [Comandos por Bluetooth](#comandos-por-bluetooth)
- [Recursos del PIC usados](#recursos-del-pic-usados)
- [Estructura del código](#estructura-del-código)
- [Cómo compilar y grabar](#cómo-compilar-y-grabar)
- [Documentación Doxygen](#documentación-doxygen)
- [Historial de versiones](#historial-de-versiones)

---

## Características

- **Modo automático:** controla clima, luz y riego según umbrales.
- **Modo manual:** cada actuador se maneja por comandos desde el celular.
- **Sin bloqueos:** el tiempo lo mide el Timer0 con una interrupción cada 1 ms, sin `delay()` largos.
- **Riego exacto:** el Timer0 apaga la bomba a los 1000 ms (en el simulador se midieron 1,004 s).
- **Servo suave:** el pulso lo genera el CCP2 en modo comparación, y la ventana se mueve 1° cada 20 ms.
- **Recepción por interrupción:** un buffer circular de 32 bytes guarda lo que llega por Bluetooth, así no se pierden comandos.
- **Código modular:** cada periférico va en su propio `.c` / `.h`, documentado con Doxygen.

## Montaje

![Montaje en protoboard](docs/img/montaje_protoboard.png)

### Materiales

| Cant. | Elemento | Nota |
|---|---|---|
| 1 | PIC16F887 (DIP-40) | Oscilador interno de 8 MHz |
| 1 | DHT11 | Temperatura y humedad del aire |
| 1 | Fotorresistencia + 10 kΩ | Divisor de voltaje |
| 1 | HW-080 | Humedad del suelo (salida AO) |
| 1 | Sensor de nivel de agua | Salida analógica |
| 1 | HC-06 + resistencias de 1 kΩ y 2 kΩ | Divisor a 3,3 V en RXD |
| 1 | LCD 16x2 HD44780 + potenciómetro de 10 kΩ | Modo de 4 bits |
| 1 | Módulo de 2 relés (activo en bajo) | Ventilador y bomba |
| 1 | Ventilador DC y bomba sumergible | La bomba necesitó unos 6,2 V para arrancar |
| 1 | Servo SG90 + condensador de 470 µF | Ventana |
| 1 | LED verde + 220 Ω | |
| 1 | Fuente de 12 V + convertidor reductor | El PIC y los módulos van a 5 V |

## Conexiones

![Circuito esquemático](docs/img/esquematico.png)

| Pin PIC | Conexión | | Pin PIC | Conexión |
|---|---|---|---|---|
| 2 · RA0 | DHT11 (pull-up de 10 kΩ) | | 15 · RC0 | Relé del ventilador (IN1) |
| 3 · RA1/AN1 | Divisor de la LDR | | 16 · RC1/CCP2 | Servo SG90 |
| 4 · RA2/AN2 | HW-080 (AO) | | 17 · RC2/CCP1 | LED verde (PWM) |
| 5 · RA3/AN3 | Sensor de agua (S) | | 18 · RC3 | Relé de la bomba (IN2) |
| 6 · RA4 | Alimentación del sensor de agua | | 25 · RC6/TX | RXD del HC-06 (por el divisor) |
| 1 · MCLR | 10 kΩ a +5 V y pulsador a GND | | 26 · RC7/RX | TXD del HC-06 |
| 11, 32 · VDD | +5 V (100 nF a VSS) | | 19, 20 · RD0, RD1 | RS y E de la LCD |
| 12, 31 · VSS | GND | | 27–30 · RD4–RD7 | D4–D7 de la LCD |

## Funcionamiento

![Diagrama de estados](docs/img/diagrama_estados.png)

**Reglas del modo automático** (se evalúan cada 2 s):

| Condición | Acción |
|---|---|
| Temperatura > 30 °C | Ventilador encendido y ventana abierta (90°) |
| Temperatura ≤ 30 °C | Ventilador apagado y ventana cerrada (0°) |
| Poca luz (ADC < 300) o temperatura < 10 °C | LED encendido |
| Suelo < 60 % y hay agua | Riego de 1 s, con al menos 20 s entre riegos |

La LCD se actualiza cada 500 ms y muestra:

```
T:<temp>C HAire:<hum>%
S:<suelo>% Ag:OK  AUTO
```

## Comandos por Bluetooth

Configuración: **9600 baudios, 8N1**. No importa si se escriben en mayúsculas o minúsculas, y el comando termina con Enter o tras 200 ms sin datos.

| Comando | Qué hace | Modo |
|---|---|---|
| `MANUAL` | Pasa a modo manual | Siempre |
| `AUTOMATICO` / `AUTO` | Vuelve al modo automático | Siempre |
| `DATOS` | Envía todas las lecturas y el estado de los actuadores | Siempre |
| `LED` | Prende o apaga el LED | Manual |
| `VENTILADOR` | Prende o apaga el ventilador | Manual |
| `VENTANA` | Abre o cierra la ventana | Manual |
| `REGAR` | Prende la bomba 1 s (si hay agua) | Manual |

Formato de la respuesta a `DATOS`:

```
--- Datos del invernadero ---
Modo: AUTOMATICO | MANUAL
Temperatura: <n> C
Humedad del aire: <n> %
Luz: <n> % (ADC <n>)
Humedad del suelo: <n> %
Nivel de agua: suficiente | insuficiente (ADC <n>)
LED: ON | OFF
Ventilador: ON | OFF
Ventana: ABIERTA | CERRADA
Bomba: ON | OFF
-----------------------------
```

## Recursos del PIC usados

| Periférico | Uso | Configuración |
|---|---|---|
| Oscilador interno | Reloj del sistema | 8 MHz (`OSCCON = 0x71`) |
| ADC | LDR, suelo y agua | 10 bits, Fosc/32, promedio de 8 muestras |
| Timer0 + interrupción | Base de tiempo | 1 ms (preescalador 1:8, recarga en 6) |
| Timer1 + CCP2 (comparación) | Pulso del servo | Periodo de 20 ms, 0,5 µs por cuenta |
| Timer2 + CCP1 (PWM) | Brillo del LED | 1953 Hz, 10 bits |
| EUSART + interrupción RX | Bluetooth | 9615 baudios (error 0,16 %) |

## Estructura del código

```
├── main.c              Arranque y lazo principal
├── config.h            Pines, umbrales y constantes
├── config_bits.c       Bits de configuración del PIC
├── interrupciones.c    ISR única (CCP2, Timer0, RX)
├── tiempo.c/.h         Tick de 1 ms y banderas periódicas
├── adc.c/.h            Conversor A/D
├── dht11.c/.h          Protocolo del DHT11
├── sensores.c/.h       Lectura y escalado de los sensores
├── pwm.c/.h            PWM del LED
├── servo.c/.h          Servo con el CCP2
├── uart.c/.h           EUSART con buffer circular
├── actuadores.c/.h     Relés, LED, ventana y riego
├── control.c/.h        Reglas del modo automático
├── bluetooth.c/.h      Comandos por Bluetooth
├── lcd.c/.h            Driver de la LCD
├── pantalla.c/.h       Pantallas y avisos de la LCD
├── texto.c/.h          Armado de texto sin printf
├── Doxyfile            Configuración de Doxygen
└── docs/               Reporte, imágenes e historial de versiones
```

Los umbrales se cambian en `config.h` (`TEMP_MAX`, `SUELO_MIN`, `LUZ_MIN_ADC`, `RIEGO_MS`, etc.).

## Cómo compilar y grabar

1. Abrir **MPLAB X** (probado con v6.35) y crear un proyecto *Standalone* para el **PIC16F887** con el compilador **XC8** (probado con v3.10).
2. Agregar todos los `.c` a *Source Files* y los `.h` a *Header Files*.
3. Compilar con **Clean and Build** (Shift + F11).
4. Grabar el `.hex` que queda en `dist/` con el PICkit.
5. Emparejar el HC-06 desde el celular (el PIN de fábrica suele ser 1234) y abrir una app de terminal Bluetooth a 9600 baudios.

## Documentación Doxygen

Todo el código está comentado en formato Doxygen. Para generar la documentación HTML:

```bash
doxygen Doxyfile
```

Después se abre `html/index.html`.

## Historial de versiones

| Versión | Cambios |
|---|---|
| 1.0 | Primera versión en PIC16F887, en un solo archivo, con teclado y EEPROM |
| 1.1 | Arreglo de la profundidad de pila y de las operaciones dentro de la ISR |
| 2.0 | Código dividido en módulos |
| 3.0 | Cambio a DHT11, LDR, HC-06, HW-080 y sensor de nivel; comandos por palabra |
| 3.1 | Se quitó código sin uso |
| 3.2 | Los relés ya no se activan al arrancar (arreglo de lectura-modificación-escritura en PORTC) |
| 3.3 | Pausa de 300 ms antes de responder por Bluetooth |

El detalle está en [`docs/historial.dox`](docs/historial.dox).
