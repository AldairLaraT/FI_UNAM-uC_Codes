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
 * Archivo:     Archivo fuente del módulo SPI
 *
 * Tarjeta de desarrollo:       EK-TM4C1294XL Evaluation board
 */


/** -----------------------------------------------------------------------------------------------
 * Archivos de cabecera
 */

#include "GPIO.h"                                                                                   /* Archivo de cabecera del módulo GPIO */
#include "SPI.h"                                                                                    /* Archivo de cabecera del módulo SPI */
#include "SYSCTL.h"                                                                                 /* Archivo de cabecera del módulo SYSCTL */


/** -----------------------------------------------------------------------------------------------
 * Variables externas
 */


/** -----------------------------------------------------------------------------------------------
 * Funciones
 */

/** -------------------------------------------
 * Función:     SSI0_Init
 * Descripción: Inicialización y configuración del SSI0.
 */

void SSI0_Init(void) {

    /** ---------------------------------------
     * Habilitación
     */

    /** 1.  Habilitar el reloj del QSSI y esperar a que esté listo. */
    SYSCTL_RCGCSSI_R |= 0x01;                                                                       /* R0: SSI0 Run Mode Clock Gating Control -> Enabled */
    while (!(SYSCTL_PRSSI_R & 0x01)) {}                                                             /* R0: SSI0 Peripheral Ready -> SSI0 is ready for access */

    /** 2.  Habilitar el reloj del GPIO y esperar a que esté listo. */
    SYSCTL_RCGCGPIO_R |= 0x0001;                                                                    /* R0: GPIO PortA Run Mode Clock Gating Control -> Enabled */
    while (!(SYSCTL_PRGPIO_R & 0x0001)) {}                                                          /* R0: GPIO PortA Peripheral Ready -> GPIO PortA is ready for access */

    /** 3.  Habilitar la función alterna. */
    GPIO_PORTA_AHB_AFSEL_R |= 0x1C;                                                                 /* PortA[4:2] => AFSEL: Alternate Function Select -> Alternate hardware function */

    /** 4.  Seleccionar las funciones alternas de SSInClk, SSInFss y SSInXDAT0 (SSInXDAT1 no se usa). */
    GPIO_PORTA_AHB_PCTL_R =
        (GPIO_PORTA_AHB_PCTL_R & ~0x000FFF00) | (15 << 16) | (15 << 12) | (15 << 8);                /* PortA[4:2] => PMC[4:2]: Port Mux Control 5..2 -> SSI0Clk/SSI0Fss/SSI0XDAT0/SSI0XDAT1 */

    /** 5.  Habilitar la función digital. */
    GPIO_PORTA_AHB_DEN_R |= 0x1C;                                                                   /* PortA[4:2] => DEN: Digital Enable -> Enabled */

    /**     Si la polaridad en reposo del reloj es "alto" (SPO = 1), habilitar la resistencia de
     *      pull-up en el pin SSInClk. */

    /** ---------------------------------------
     * Configuración del formato de trama
     */

    /** 1.  Deshabilitar el QSSI. */
    SSI0_CR1_R &= ~0x02;                                                                            /* SSI0 => SSE: QSSI Synchronous Serial Port Enable -> Disabled */

    /** 2.  Seleccionar la operación como maestro o esclavo. */
    SSI0_CR1_R &= ~0x04;                                                                            /* SSI0 => MS: QSSI Master/Slave Select -> Configured as a master */

    /** 3.  Configurar la fuente de reloj. */
    SSI0_CC_R = 0x5;                                                                                /* SSI0 => CS: QSSI Baud Clock Source -> Alternate clock source as defined by ALTCLKCFG (default: PIOSC) */

    /** 4.  Configurar el divisor preescalador del reloj. */
    SSI0_CPSR_R = 2;                                                                                /* SSI0 => CPSDVSR: QSSI Clock Prescale Divisor */

    /** 5.  Configurar las funciones del protocolo. */
    SSI0_CR0_R = (SSI0_CR0_R & ~0xFFFF) | (1 << 8) | (0xF << 0);
        /** (SSI0_CR0_R & ~0xFFFF)      ->  Máscara para limpiar los campos de configuración.
         *     SCR = 1     -> SSI0 => SCR: QSSI Serial Clock Rate
         *     SPH = 0     -> SSI0 => SPH: QSSI Serial Clock Phase -> Data is captured on the first clock edge transition
         *     SPO = 0     -> SSI0 => SPO: QSSI Serial Clock Polarity -> A steady state Low value is placed on the SSInClk pin
         *     FRF = 0x0   -> SSI0 => FRF: QSSI Frame Format Select -> Freescale SPI Frame Format
         *     DSS = 0xF   -> SSI0 => DSS: QSSI Data Size Select -> 16-bit data
         */

    /** 6.  Opcional: configurar el canal uDMA y habilitar las funciones del DMA. */

    /** 7.  Habilitar el QSSI. */
    SSI0_CR1_R |= 0x02;                                                                             /* SSI0 => SSE: QSSI Synchronous Serial Port Enable -> Enabled */

}

/** -------------------------------------------
 * Función:     SSI0_Busy_wait
 * Descripción: Esperar a que termine la última operación y el controlador SSI0 esté libre.
 */

void SSI0_Busy_wait() {

    /** Esperar a que el controlador SSI0 esté libre. */
    while (SSI0_SR_R & 0x10) {}                                                                     /* SSI0 => BSY: QSSI Busy Bit -> The QSSI is idle */

}

/** -------------------------------------------
 * Función:     SSI0_TRANSMIT
 * Descripción: Transmisión de un dato con SSI0.
 */

void SSI0_TRANSMIT(uint8_t Data) {

    /**
     * De acuerdo con el datasheet del MCP41010, se debe enviar un dato de 16 bits con la siguiente
     * estructura:
     *
     *  [15:12]  Command Selection Bits
     *      0x0 | None:       No Command will be executed.
     *      0x1 | Write Data: Write the data contained in Data Byte to the potentiometer.
     *      0x2 | Shutdown:   Potentiometer determined by potentiometer selection bits will enter Shutdown Mode.
     *      0x3 | None:       No Command will be executed.
     *
     *  [11:8]   Potentiometer Selection Bits
     *      0x0 | Dummy Code:       No Command will be executed.
     *      0x1 | Command executed on Potentiometer 0.
     *      0x2 | Command executed on Potentiometer 1.
     *      0x3 | Command executed on both Potentiometers.
     *
     *  [7:0]    Data Byte
     *
     * NOTAS:
     *  1. Command Selection Bits -> En este código siempre se usa el comando "Write Data".
     *  2. Potentiometer Selection Bits -> Al usar el MCP41010 que contiene solo un potenciómetro,
     *                                     siempre se ejecuta el comando en el potenciómetro 0.
     */

    SSI0_Busy_wait();                                                                               /* Esperar a que termine la última operación y el controlador SSI0 esté libre */
    SSI0_DR_R = (0x1000 | 0x0100 | Data);                                                           /* SSI0 => DATA: QSSI Receive/Transmit Data */

}
