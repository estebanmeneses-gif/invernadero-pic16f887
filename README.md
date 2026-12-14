# Invernadero automatizado con PIC16F887

Laboratorio final de Microcontroladores. Es un invernadero a escala que mide temperatura, humedad del aire, luz, humedad del suelo y nivel de agua, y con eso maneja un ventilador, una ventana con servo, un LED y una bomba de riego. Se puede vigilar y manejar desde el celular por Bluetooth.

**Integrantes:** Esteban Camilo Meneses, Juan Esteban Burbano y Carlos Alberto Iter Garcés.

Versión del firmware: **3.3** (el historial completo está en `docs/historial.dox` y en la documentación Doxygen).

## Hardware

| Pin PIC | Conexión |
|---|---|
| RA0 | DHT11 (dato, pull-up 10 kΩ) |
| RA1 / AN1 | Fotorresistencia en divisor con 10 kΩ |
| RA2 / AN2 | HW-080, salida AO (humedad del suelo) |
| RA3 / AN3 | Sensor de nivel de agua, señal S |
| RA4 | Alimentación del sensor de agua (solo al medir) |
| RC0 | Relé del ventilador (activo en bajo) |
| RC1 / CCP2 | Servo SG90 de la ventana |
| RC2 / CCP1 | LED verde con 220 Ω (PWM) |
| RC3 | Relé de la bomba (activo en bajo) |
| RC6 / TX | RXD del HC-06 a través de divisor 1 kΩ / 2 kΩ |
| RC7 / RX | TXD del HC-06 |
| RD0, RD1 | RS y E de la LCD 16x2 |
| RD4–RD7 | D4–D7 de la LCD (RW a GND) |

Reloj interno de 8 MHz, alimentación de 5 V.

## Comandos por Bluetooth (9600 baudios, 8N1)

| Comando | Qué hace | Modo |
|---|---|---|
| `MANUAL` | Pasa a modo manual | Siempre |
| `AUTOMATICO` o `AUTO` | Vuelve al modo automático | Siempre |
| `DATOS` | Envía todas las lecturas y el estado de los actuadores | Siempre |
| `LED` | Prende o apaga el LED | Manual |
| `VENTILADOR` | Prende o apaga el ventilador | Manual |
| `VENTANA` | Abre o cierra la ventana | Manual |
| `REGAR` | Prende la bomba 1 s | Manual |

No importa si se escribe en mayúsculas o minúsculas. El comando termina con Enter o tras 200 ms sin recibir nada.

## Cómo compilar

1. Abrir MPLAB X (probado con v6.35) y crear un proyecto para el PIC16F887 con el compilador XC8 (probado con v3.10).
2. Agregar todos los `.c` a *Source Files* y los `.h` a *Header Files*.
3. *Clean and Build* (Shift + F11) y grabar el `.hex` con el PICkit.

## Documentación

Con Doxygen instalado, ejecutar `doxygen Doxyfile` en esta carpeta y abrir `html/index.html`.
