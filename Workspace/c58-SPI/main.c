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
 * Tarjeta de desarrollo:       EK-TM4C1294XL Evaluation board
 */


/** -----------------------------------------------------------------------------------------------
 * Archivos de cabecera
 */

#include <stdint.h>                                                                                 /* Tipos enteros con tamaños fijos */
#include "GPIO.h"                                                                                   /* Archivo de cabecera del módulo GPIO */
#include "GPTM.h"                                                                                   /* Archivo de cabecera del módulo GPTM */
#include "NVIC.h"                                                                                   /* Archivo de cabecera del módulo NVIC */
#include "SPI.h"                                                                                    /* Archivo de cabecera del módulo SPI */
#include "SYSCTL.h"                                                                                 /* Archivo de cabecera del módulo SYSCTL */
#include "SysTick.h"                                                                                /* Archivo de cabecera del módulo SysTick */


/** -----------------------------------------------------------------------------------------------
 * Variables globales
 */

volatile uint8_t Potentiometer_Data = 0;                                                            /* Valor enviado al potenciómetro */
volatile uint8_t Potentiometer_Step = 2;                                                            /* Valor de incremento para actualizar el valor del potenciómetro */
uint32_t Bounce_Delay = 200000;                                                                     /* Valor de carga del SysTick para un retardo de rebote de 50ms (f = 4MHz) */
int Counter_aux = 1;                                                                                /* Contador auxiliar para calcular el tamaño del incremento */


/** -----------------------------------------------------------------------------------------------
 * Función principal
 */

int main (void) {

    GPIO_PortF_Init();                                                                              /* Inicialización y configuración del puerto GPIO F */
    GPIO_PortJ_Init();                                                                              /* Inicialización y configuración del puerto GPIO J */
    GPIO_PortN_Init();                                                                              /* Inicialización y configuración del puerto GPIO N */
    SSI0_Init();                                                                                    /* Inicialización y configuración del SSI0 */
    GPTM0A_Periodic_Init(624, 0);                                                                   /* Inicialización y configuración del temporizador GPTM0 (subtimer A) en modo periodic */
    GPTM0A_Periodic_Enable();                                                                       /* Habilitación del temporizador GPTM0 (subtimer A) en modo Periodic */

    GPIO_PORTN_DATA_R = 0x02;                                                                       /* Step = 2 -> LED D1 on */

    while (1) {

        /** Generación de una señal diente de sierra. */
        SSI0_TRANSMIT(Potentiometer_Data);                                                          /* Transmisión de un dato con SSI0 */
        Potentiometer_Data += Potentiometer_Step;

        GPTM0A_Periodic_Wait();                                                                     /* Esperar el time-out del temporizador GPTM0 (subtimer A) */

    }
}
