/** -----------------------------------------------------------------------------------------------
 * Universidad Nacional Autónoma de México (UNAM)
 * Facultad de Ingeniería | Departamento de Electrónica
 *
 * Asignatura:  Microprocesadores y Microcontroladores
 * Profesor:    M.I. Christo Aldair Lara Tenorio
 * Fecha:       09 de diciembre de 2026
 *
 * Tema 09:     Periféricos
 * Código 58:   Serial Peripheral Interface (SPI)
 * Descripción: Código en lenguaje C que utiliza el módulo SSI0 (PA[4,3,2]) con velocidad de 4 MHz
 *              para comunicarse con un potenciómetro digital MCP41010 y generar una señal rampa con
 *              frecuencia configurable.
 *
 * Archivo:     Archivo fuente del módulo NVIC
 *
 * Tarjeta de desarrollo:       EK-TM4C1294XL Evaluation board
 */


/** -----------------------------------------------------------------------------------------------
 * Archivos de cabecera
 */

#include "GPIO.h"                                                                                   /* Archivo de cabecera del módulo GPIO */
#include "NVIC.h"                                                                                   /* Archivo de cabecera del módulo NVIC */
#include "SysTick.h"                                                                                /* Archivo de cabecera del módulo SysTick */


/** -----------------------------------------------------------------------------------------------
 * Variables externas
 */

volatile extern uint8_t Potentiometer_Data;
volatile extern uint8_t Potentiometer_Step;
extern uint32_t Bounce_Delay;                                                                       /* Valor de carga del SysTick para el retardo de rebote */
extern int Counter_aux;


/** -----------------------------------------------------------------------------------------------
 * Funciones
 */

/** -------------------------------------------
 * Función:     GPIO_PortJ_Handler
 * Descripción: Rutina de servicio de interrupción (ISR) del GPIO PortJ.
 */

void GPIO_PortJ_Handler(void) {

    /** Limpiar la bandera de interrupción. */
    GPIO_PORTJ_AHB_ICR_R = (GPIO_PORTJ_AHB_MIS_R & 0x03);                                           /* PortJ => IC: Interrupt Clear -> Interrupt cleared */

    /** Retardo de rebote. */
    SysTick_Init_OneShot (Bounce_Delay);                                                            /* Inicialización y configuración del SysTick en modo one-shot */
    while (!(NVIC_ST_CTRL_R & NVIC_ST_CTRL_COUNT)) {}                                               /* SysTick => COUNT: Count Flag -> The SysTick timer has counted to 0 */

    /** Confirmar qué botón se presionó. */
    if (!(GPIO_PORTJ_AHB_DATA_R & 0x01)) {                                                          /* IF (SW1 -> on) */
        if (Counter_aux > 1) {
            Counter_aux--;
        }
    }

    if (!(GPIO_PORTJ_AHB_DATA_R & 0x02)) {                                                          /* IF (SW2 -> on) */
        if (Counter_aux < 4) {
            Counter_aux++;
        }
    }

    /** Calcular el incremento aplicado al valor del potenciómetro. */
    Potentiometer_Data = 0;
    Potentiometer_Step = 1 << Counter_aux;

    /** Encender el LED correspondiente al incremento. */
    GPIO_PORTN_DATA_R = 0x00;                                                                       /* LED D1, D2 -> off */
    GPIO_PORTF_AHB_DATA_R = 0x00;                                                                   /* LED D3, D4 -> off */

    switch (Counter_aux) {
        case 1:
            GPIO_PORTN_DATA_R |= 0x02;
            break;

        case 2:
            GPIO_PORTN_DATA_R |= 0x01;
            break;

        case 3:
            GPIO_PORTF_AHB_DATA_R  |= 0x10;
            break;

        case 4:
            GPIO_PORTF_AHB_DATA_R  |= 0x01;
            break;

        default:
            break;
    }

}
