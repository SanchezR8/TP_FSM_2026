#include "mylib.h"
#include "pinout.h"

/* Variables de temporizacion SysTick (1 ms) */
static volatile unsigned int tiempo_restante = 0;
static volatile unsigned char timer_activo = 0;
static volatile unsigned int contador_heartbeat_ms = 0;

/* Variables de estado interno del driver */
static unsigned int nivel_actual_l = 500;
static accion_recuperacion_t modo_recup_actual = RECUPERAR_REANUDAR;

/* Callback ejecutado cada 1 ms por interrupcion del Timer */
static void isr_systick_1ms(void) 
{
    driver_tick_1ms();
    contador_heartbeat_ms++;
}

void init_driver(void) 
{
    /* 1. Inicializacion de Actuadores */
    GpioInitStructure_AVR salidas;
    salidas.port = ACTUADORES_PORT;
    salidas.modo = avr_GPIO_mode_Output;
    salidas.pines = ACTUADORES_PINES_MASK;
    init_gpio(salidas);

    driver_bomba_off();
    driver_valvula_off();
    driver_alarma_off();
    clear_pin(ACTUADORES_OUT_REG, LED_ESTADO_PIN);

    /* 2. Inicializacion de Sensores y Pulsadores */
    GpioInitStructure_AVR entradas;
    entradas.port = ENTRADAS_PORT;
    entradas.modo = avr_GPIO_mode_Input;
    entradas.pines = ENTRADAS_PINES_MASK;
    init_gpio(entradas);

    set_pin(ENTRADAS_OUT_REG, ENTRADAS_PINES_MASK);

    /* 3. Inicializacion del Sensor Analogico de Nivel */
    SENSOR_NIVEL_DDR &= ~(1 << SENSOR_NIVEL_BIT);
    ADMUX = (1 << REFS0) | (SENSOR_NIVEL_CANAL_MUX & 0x07);
    ADCSRA = (1 << ADEN) | (1 << ADSC) | (1 << ADFR) |
             (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

    /* 4. Inicializacion del SysTick no bloqueante */
    SystickInitStructure_AVR systick_cfg;
    systick_cfg.timernumber = SYSTICK_TIMER;
    systick_cfg.time_ms = SYSTICK_BASE_MS;
    systick_cfg.avr_systick_handler = isr_systick_1ms;
    init_Systick_timer(systick_cfg);

    /* Habilitar interrupciones globales */
    sei();
}

/* --- Control de Actuadores --- */
void driver_bomba_on(void) 
{
    set_pin(ACTUADORES_OUT_REG, BOMBA_PIN);
}

void driver_bomba_off(void) 
{
    clear_pin(ACTUADORES_OUT_REG, BOMBA_PIN);
}

void driver_valvula_on(void) 
{
    set_pin(ACTUADORES_OUT_REG, VALVULA_PIN);
}

void driver_valvula_off(void) 
{
    clear_pin(ACTUADORES_OUT_REG, VALVULA_PIN);
}

void driver_alarma_on(void) 
{
    set_pin(ACTUADORES_OUT_REG, ALARMA_PIN);
}

void driver_alarma_off(void) 
{
    clear_pin(ACTUADORES_OUT_REG, ALARMA_PIN);
}

void driver_led_estado_toggle(void) 
{
    ACTUADORES_OUT_REG ^= LED_ESTADO_PIN;
}

/* --- Lectura de Sensores --- */
unsigned int driver_leer_nivel_l(void) 
{
    unsigned int adc_val = ADC;
    nivel_actual_l = (unsigned int)(((unsigned long)adc_val * CAPACIDAD_TANQUE_L) / 1023UL);
    return nivel_actual_l;
}

unsigned char driver_paro_emergencia(void) 
{
    return (!BTN_PARO_IN) ? 1 : 0;
}

unsigned char driver_falla_activa(void) 
{
    return (!SENSOR_FALLA_IN) ? 1 : 0;
}

unsigned char driver_reset_solicitado(void) 
{
    return (!BTN_RESET_IN) ? 1 : 0;
}

accion_recuperacion_t driver_modo_recuperacion(void) 
{
    if (!SEL_MODO_RECUP_IN) 
    {
        return RECUPERAR_VACIAR;
    }
    return modo_recup_actual;
}

void driver_iniciar_timer(unsigned int ms) 
{
    tiempo_restante = ms;
    timer_activo = 1;
}

unsigned char driver_timer_termino(void) 
{
    if (timer_activo && tiempo_restante == 0) 
    {
        timer_activo = 0;
        return 1;
    }
    return 0;
}

void driver_tick_1ms(void) 
{
    if (timer_activo && tiempo_restante > 0) 
    {
        tiempo_restante--;
    }
}

void driver_enviar_telemetria(estados_t estado_actual) 
{
    (void)estado_actual;
    if (contador_heartbeat_ms >= 500) 
    {
        contador_heartbeat_ms = 0;
        driver_led_estado_toggle();
    }
}