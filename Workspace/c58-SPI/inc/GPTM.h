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
 * Archivo:     Archivo de cabecera del módulo GPTM
 *
 * Tarjeta de desarrollo:       EK-TM4C1294XL Evaluation board
 */


#ifndef GPTM_H                                                                                      /* Verificar si GPTM_H no ha sido definido previamente */
#define GPTM_H                                                                                      /* Definir GPTM_H para evitar inclusiones múltiples del mismo archivo */


/** -----------------------------------------------------------------------------------------------
 * Archivos de cabecera
 */

#include <stdint.h>                                                                                 /* Tipos enteros con tamaños fijos */


/** -----------------------------------------------------------------------------------------------
 * Definiciones y macros
 * General-Purpose Timer Module (GPTM) registers                                                       pp.974   Register map
 */
    /** GPTM module 0 (TIMER0) */
#define TIMER0_CFG_R                (*((volatile uint32_t *)0x40030000))                            /* pp.976   GPTM Configuration */
#define TIMER0_TAMR_R               (*((volatile uint32_t *)0x40030004))                            /* pp.977   GPTM Timer A Mode */
#define TIMER0_CTL_R                (*((volatile uint32_t *)0x4003000C))                            /* pp.986   GPTM Control */
#define TIMER0_RIS_R                (*((volatile uint32_t *)0x4003001C))                            /* pp.996   GPTM Raw Interrupt Status */
#define TIMER0_ICR_R                (*((volatile uint32_t *)0x40030024))                            /* pp.1002  GPTM Interrupt Clear */
#define TIMER0_TAILR_R              (*((volatile uint32_t *)0x40030028))                            /* pp.1004  GPTM Timer A Interval Load */
#define TIMER0_TAPR_R               (*((volatile uint32_t *)0x40030038))                            /* pp.1008  GPTM Timer A Prescale */


/** -------------------------------------------
 * Bit fields
 */
    //  Bit fields in the TIMER_RIS register                                                           pp.996
#define TIMER_RIS_TATORIS           0x00000001                                                      /* GPTM Timer A Time-Out Raw Interrupt */


/** -----------------------------------------------------------------------------------------------
 * Prototipos de funciones
 */

void GPTM0A_Periodic_Init(uint16_t LoadValue, uint8_t PrescalerValue);                              /* Inicialización y configuración del temporizador GPTM0 (subtimer A) en modo periodic */
void GPTM0A_Periodic_Enable();                                                                      /* Habilitación del temporizador GPTM0 (subtimer A) en modo Periodic */
void GPTM0A_Periodic_Wait();                                                                        /* Esperar el time-out del temporizador GPTM0 (subtimer A) */


#endif                                                                                              /* GPTM_H */
