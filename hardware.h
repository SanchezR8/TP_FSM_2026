#ifndef PINOUT_H
#define PINOUT_H

#include "avr_api.h"

/* Actuadores (Salidas Digitales en PORTB) */
#define ACTUADORES_PORT         avr_GPIO_B
#define ACTUADORES_OUT_REG      avr_GPIOB_OUT

#define BOMBA_PIN               avr_GPIO_PIN_0      /* PB0 */
#define VALVULA_PIN             avr_GPIO_PIN_1      /* PB1 */
#define ALARMA_PIN              avr_GPIO_PIN_2      /* PB2 */
#define LED_ESTADO_PIN          avr_GPIO_PIN_3      /* PB3 */

#define ACTUADORES_PINES_MASK   (BOMBA_PIN | VALVULA_PIN | ALARMA_PIN | LED_ESTADO_PIN)

/* Sensores y Pulsadores (Entradas Digitales en PORTD) */
#define ENTRADAS_PORT           avr_GPIO_D
#define ENTRADAS_OUT_REG        avr_GPIOD_OUT

#define BTN_PARO_PIN            avr_GPIO_PIN_0      /* PD0 */
#define BTN_RESET_PIN           avr_GPIO_PIN_1      /* PD1 */
#define SENSOR_FALLA_PIN        avr_GPIO_PIN_2      /* PD2 */
#define SEL_MODO_RECUP_PIN      avr_GPIO_PIN_3      /* PD3 */

#define ENTRADAS_PINES_MASK     (BTN_PARO_PIN | BTN_RESET_PIN | SENSOR_FALLA_PIN | SEL_MODO_RECUP_PIN)

/* Lectura bit a bit de cada entrada */
#define BTN_PARO_IN             avr_GPIOD_IN_0
#define BTN_RESET_IN            avr_GPIOD_IN_1
#define SENSOR_FALLA_IN         avr_GPIOD_IN_2
#define SEL_MODO_RECUP_IN       avr_GPIOD_IN_3

/*  Sensor Analogico de Nivel (ADC0 en PF0) */
#define SENSOR_NIVEL_DDR        DDRF
#define SENSOR_NIVEL_BIT        PF0
#define SENSOR_NIVEL_CANAL_MUX  0              /* Canal ADC0 */

/* Temporizador del Sistema (SysTick) */
#define SYSTICK_TIMER           avr_TIM0
#define SYSTICK_BASE_MS         1

#endif