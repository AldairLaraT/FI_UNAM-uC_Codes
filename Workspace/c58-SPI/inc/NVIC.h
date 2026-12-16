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
 * Archivo:     Archivo de cabecera del módulo NVIC
 *
 * Tarjeta de desarrollo:       EK-TM4C1294XL Evaluation board
 */


#ifndef NVIC_H                                                                                      /* Verificar si NVIC_H no ha sido definido previamente */
#define NVIC_H                                                                                      /* Definir NVIC_H para evitar inclusiones múltiples del mismo archivo */


/** -----------------------------------------------------------------------------------------------
 * Archivos de cabecera
 */

#include <stdint.h>                                                                                 /* Tipos enteros con tamaños fijos */


/** -----------------------------------------------------------------------------------------------
 * Definiciones y macros
 * Nested Vectored Interrupt Controller (NVIC) registers                                               pp.146   Register map
 */
#define NVIC_EN1_R                  (*((volatile uint32_t *)0xE000E104))                            /* pp.154   Interrupt 32-63 Set Enable */
#define NVIC_PRI12_R                (*((volatile uint32_t *)0xE000E430))                            /* pp.159   Interrupt 48-51 Priority */


/** -----------------------------------------------------------------------------------------------
 * Prototipos de funciones
 */

void GPIO_PortJ_Handler(void);                                                                      /* Rutina de servicio de interrupción (ISR) del GPIO PortJ */


#endif                                                                                              /* NVIC_H */
