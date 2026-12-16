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
 * Archivo:     Archivo fuente del módulo GPTM
 *
 * Tarjeta de desarrollo:       EK-TM4C1294XL Evaluation board
 */


/** -----------------------------------------------------------------------------------------------
 * Archivos de cabecera
 */

#include "GPTM.h"                                                                                   /* Archivo de cabecera del módulo GPTM */
#include "SYSCTL.h"                                                                                 /* Archivo de cabecera del módulo SYSCTL */


/** -----------------------------------------------------------------------------------------------
 * Variables externas
 */


/** -----------------------------------------------------------------------------------------------
 * Funciones
 */

/** -------------------------------------------
 * Función:     GPTM0A_Periodic_Init
 * Descripción: Inicialización y configuración del temporizador GPTM0 (subtimer A) en modo Periodic.
 */

void GPTM0A_Periodic_Init(uint16_t LoadValue, uint8_t PrescalerValue) {

    /** 0.  Habilitar el reloj del GPTM y esperar a que esté listo. */
    SYSCTL_RCGCTIMER_R |= 0x01;                                                                     /* R0: 16/32-Bit GPTM0 Run Mode Clock Gating Control -> Enabled */
    while (!(SYSCTL_PRTIMER_R & 0x01)) {}                                                           /* R0: 16/32-Bit GPTM0 Peripheral Ready -> 16/32-Bit GPTM0 is ready for access */

    /** 1.  Deshabilitar el GPTM. */
    TIMER0_CTL_R &= ~0x01;                                                                          /* GPTM0 => TAEN: GPTM Timer A Enable -> Disabled */

    /** 2.  Configurar la operación global. */
    TIMER0_CFG_R = 0x04;                                                                            /* GPTM0 => GPTMCFG: GPTM Configuration -> 16-bit timer configuration */

    /** 3.  Seleccionar el modo de operación. */
    TIMER0_TAMR_R |= 0x02;                                                                          /* GPTM0 => TAMR: GPTM Timer A Mode -> Periodic Timer mode */

    /** 4.  Opcional: opciones del modo. */
    TIMER0_TAMR_R = (TIMER0_TAMR_R & ~0x00F0) | (0x0 << 4);
        /** (TIMER0_TAMR_R & ~0x00F0)   ->  Máscara para limpiar los campos relacionados a la configuración del temporizador en modo periodic.
         * (0x0 << 4)      Campos de configuración:
         *     TASNAPS = 0 ->  GPTM0 => TASNAPS: GPTM Timer A Snap-Shot Mode -> Snap-shot mode is disabled
         *     TAWOT   = 0 ->  GPTM0 => TAWOT: GPTM Timer A Wait-on-Trigger -> Timer A begins counting as soon as it is enabled
         *     TAMIE   = 0 ->  GPTM0 => TAMIE: GPTM Timer A Match Interrupt Enable -> The match interrupt is disabled for match events
         *     TACDIR  = 0 ->  GPTM0 => TACDIR: GPTM Timer A Match Count Direction -> The timer counts down
         */

    /** 5.  Cargar el valor inicial/final y el preescalador. */
    TIMER0_TAILR_R = LoadValue;                                                                     /* GPTM0 => TAILR: GPTM Timer A Interval Load Register -> Loads the counter for Timer A */
    TIMER0_TAPR_R = PrescalerValue;                                                                 /* GPTM0 => TAPSR: GPTM Timer A Prescale -> Loads the prescaler for Timer A */

    /** 6.  Si hay interrupción, desenmascarar la interrupción local. */

}

/** -------------------------------------------
 * Función:     GPTM0A_Periodic_Enable
 * Descripción: Habilitación del temporizador GPTM0 (subtimer A) en modo Periodic.
 */

void GPTM0A_Periodic_Enable() {

    /** 7.  Habilitar el temporizador para que comience a contar. */
    TIMER0_CTL_R |= 0x01;                                                                           /* GPTM0 => TAEN: GPTM Timer A Enable -> Enabled and begins counting */

}

/** -------------------------------------------
 * Función:     GPTM0A_Periodic_Wait
 * Descripción: Esperar el time-out del temporizador GPTM0 (subtimer A).
 */

void GPTM0A_Periodic_Wait() {

    /** 8.  Si no se utiliza interrupción, monitorear (por polling) la bandera de interrupción
     *      cruda del time-out. */
    while (!(TIMER0_RIS_R & TIMER_RIS_TATORIS)) {}                                                  /* GPTM0 => TATORIS: GPTM Timer A Time-Out Raw Interrupt -> Timer A has timed out */

    /** Limpiar la bandera de estado de interrupción cruda. */
    TIMER0_ICR_R |= 0x01;                                                                           /* GPTM0 => TATOCINT: GPTM Timer A Time-Out Raw Interrupt -> TATORIS bit (GPTMRIS) and TATOMIS bit (GPTMMIS) cleared */

}
