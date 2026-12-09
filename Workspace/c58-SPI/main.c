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
 * Descripción: Código en lenguaje C que utiliza el módulo SSI0 (PA[4,3,2]) con velocidad ...
 *              para comunicarse con un potenciómetro digital MCP41010.
 *
 * Tarjeta de desarrollo:       EK-TM4C1294XL Evaluation board
 */


/** -----------------------------------------------------------------------------------------------
 * Archivos de cabecera
 */

#include <stdint.h>                                                                                 /* Tipos enteros con tamaños fijos */
#include "GPIO.h"                                                                                   /* Archivo de cabecera del módulo GPIO */
#include "NVIC.h"                                                                                   /* Archivo de cabecera del módulo NVIC */
#include "SPI.h"                                                                                    /* Archivo de cabecera del módulo SPI */
#include "SYSCTL.h"                                                                                 /* Archivo de cabecera del módulo SYSCTL */
#include "SysTick.h"                                                                                /* Archivo de cabecera del módulo SysTick */


/** -----------------------------------------------------------------------------------------------
 * Variables globales
 */

uint32_t Bounce_Delay = 200000;                                                                     /* Valor de carga del SysTick para un retardo de rebote de 50ms (f = 4MHz) */


/** -----------------------------------------------------------------------------------------------
 * Función principal
 */

int main (void) {

    GPIO_PortF_Init();                                                                              /* Inicialización y configuración del puerto GPIO F */
    GPIO_PortJ_Init();                                                                              /* Inicialización y configuración del puerto GPIO J */
    GPIO_PortN_Init();                                                                              /* Inicialización y configuración del puerto GPIO N */
    SSI0_Init();                                                                                    /* Inicialización y configuración del SSI0 */

    while (1) {

    }
}
