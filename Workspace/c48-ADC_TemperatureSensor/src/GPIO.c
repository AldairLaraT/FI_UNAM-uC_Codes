/** -----------------------------------------------------------------------------------------------
 * Universidad Nacional Autónoma de México (UNAM)
 * Facultad de Ingeniería | Departamento de Electrónica
 *
 * Asignatura:  Microprocesadores y Microcontroladores
 * Profesor:    M.I. Christo Aldair Lara Tenorio
 * Fecha:       04 de noviembre de 2025
 *
 * Tema 09:     Periféricos
 * Código 48:   Convertidor analógico digital (ADC): Sensor de temperatura embebido
 * Descripción: Código en lenguaje C que configura el módulo ADC_0, empleando el secuenciador de
 *              muestras SS_3 para leer el valor del sensor de temperatura embebido en el
 *              microcontrolador y usar los LED de usuario de la tarjeta de desarrollo como
 *              indicador de la temperatura.
 *
 * Archivo:     Archivo fuente del módulo GPIO
 *
 * Tarjeta de desarrollo:       EK-TM4C1294XL Evaluation board
 */


/** -----------------------------------------------------------------------------------------------
 * Archivos de cabecera
 */

#include "GPIO.h"                                                                                   /* Archivo de cabecera del módulo GPIO */
#include "SYSCTL.h"                                                                                 /* Archivo de cabecera del módulo SYSCTL */


/** -----------------------------------------------------------------------------------------------
 * Variables externas
 */


/** -----------------------------------------------------------------------------------------------
 * Funciones
 */

/** -------------------------------------------
 * Función:     GPIO_PortF_Init
 * Descripción: Inicialización y configuración del puerto GPIO F.
 */

void GPIO_PortF_Init(void) {

    /** 1.  Habilitar el reloj del GPIO y esperar a que esté listo. */
    SYSCTL_RCGCGPIO_R |= 0x0020;                                                                    /* R5: GPIO PortF Run Mode Clock Gating Control -> Enabled */
    while (!(SYSCTL_PRGPIO_R & 0x0020)) {}                                                          /* R5: GPIO PortF Peripheral Ready -> GPIO PortF is ready for access */

    /** 2.  Configurar la dirección. */
    GPIO_PORTF_AHB_DIR_R |= 0x11;                                                                   /* PortF[4,0] => DIR: GPIO Data direction -> Output */

    /** 3.  Deshabilitar la función alterna. */

    /** 4.  Configurar el modo de controlador extendido. */

    /** 5.  Configurar el driver de 4mA. */

    /** 6.  Configurar el driver de 8mA. */

    /** 7.  Configurar el driver de 12mA. */

    /** 8.  Configurar como open drain y la resistencia de pull-up / pull-down. */

    /** 9.  Habilitar la función digital. */
    GPIO_PORTF_AHB_DEN_R |= 0x11;                                                                   /* PortF[4,0] => DEN: Digital Enable -> Enabled */

    /** 10. Si hay interrupción, configurar la sensibilidad y el tipo de evento. Además de
     *      desenmascarar la interrupción local. */

}

/** -------------------------------------------
 * Función:     GPIO_PortN_Init
 * Descripción: Inicialización y configuración del puerto GPIO N.
 */

void GPIO_PortN_Init(void) {

    /** 1.  Habilitar el reloj del GPIO y esperar a que esté listo. */
    SYSCTL_RCGCGPIO_R |= 0x1000;                                                                    /* R12: GPIO PortN Run Mode Clock Gating Control -> Enabled */
    while (!(SYSCTL_PRGPIO_R & 0x1000)) {}                                                          /* R12: GPIO PortN Peripheral Ready -> GPIO PortN is ready for access */

    /** 2.  Configurar la dirección. */
    GPIO_PORTN_DIR_R |= 0x03;                                                                       /* PortN[1,0] => DIR: GPIO Data direction -> Output */

    /** 3.  Deshabilitar la función alterna. */

    /** 4.  Configurar el modo de controlador extendido. */

    /** 5.  Configurar el driver de 4mA. */

    /** 6.  Configurar el driver de 8mA. */

    /** 7.  Configurar el driver de 12mA. */

    /** 8.  Configurar como open drain y la resistencia de pull-up / pull-down. */

    /** 9.  Habilitar la función digital. */
    GPIO_PORTN_DEN_R |= 0x03;                                                                       /* PortN[1,0] => DEN: Digital Enable -> Enabled */

    /** 10. Si hay interrupción, configurar la sensibilidad y el tipo de evento. Además de
     *      desenmascarar la interrupción local. */

}
