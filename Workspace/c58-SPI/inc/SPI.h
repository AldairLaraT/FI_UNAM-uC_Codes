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
 * Archivo:     Archivo de cabecera del módulo SPI
 *
 * Tarjeta de desarrollo:       EK-TM4C1294XL Evaluation board
 */


#ifndef SPI_H                                                                                       /* Verificar si SPI_H no ha sido definido previamente */
#define SPI_H                                                                                       /* Definir SPI_H para evitar inclusiones múltiples del mismo archivo */


/** -----------------------------------------------------------------------------------------------
 * Archivos de cabecera
 */

#include <stdint.h>                                                                                 /* Tipos enteros con tamaños fijos */


/** -----------------------------------------------------------------------------------------------
 * Definiciones y macros
 * Synchronous Serial Interface (SSI) registers                                                        pp.1243  Register map
 */
    /** SSI module 0 (SSI0) */
#define SSI0_CR0_R                  (*((volatile uint32_t *)0x40008000))                            /* pp.1245  QSSI Control 0 */
#define SSI0_CR1_R                  (*((volatile uint32_t *)0x40008004))                            /* pp.1247  QSSI Control 1 */
#define SSI0_DR_R                   (*((volatile uint32_t *)0x40008008))                            /* pp.1249  QSSI Data */
#define SSI0_SR_R                   (*((volatile uint32_t *)0x4000800C))                            /* pp.1250  QSSI Status */
#define SSI0_CPSR_R                 (*((volatile uint32_t *)0x40008010))                            /* pp.1252  QSSI Clock Prescale */
#define SSI0_CC_R                   (*((volatile uint32_t *)0x40008FC8))                            /* pp.1262  QSSI Clock Configuration */


/** -----------------------------------------------------------------------------------------------
 * Prototipos de funciones
 */

void SSI0_Init();                                                                                   /* Inicialización y configuración del SSI0 */
void SSI0_Busy_wait();                                                                              /* Esperar a que termine la última operación y el controlador SSI0 esté libre */
void SSI0_TRANSMIT(uint8_t Data);                                                                   /* Transmisión de un dato con SSI0 */


#endif                                                                                              /* SPI_H */
