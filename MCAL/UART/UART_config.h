/*************************************************************/
/*************************************************************/
/**************   Author:Hisham Khairy    ********************/
/**************   Layer: MCAL   		  ********************/
/**************   SWC:   UART_Config       ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/
/*************************************************************/
/* Configurations based on ATmega32 Datasheet - USART section */
/*************************************************************/

#ifndef UART_CONFIG_H_
#define UART_CONFIG_H_

/*============================================================================*/
/* System Clock Frequency (used for UBRR calculation)                          */
/* Datasheet: Table 60 - Equations for Calculating Baud Rate Register Setting  */
/*----------------------------------------------------------------------------*/
#define UART_F_CPU		8000000UL

/*============================================================================*/
/* Baud Rate Selection                                                         */
/* Datasheet: BAUD = fOSC / (N * (UBRR + 1)) where N depends on selected mode  */
/*----------------------------------------------------------------------------*/
/* Options:                                                                    */
/*  UART_BAUD_2400, UART_BAUD_4800, UART_BAUD_9600, UART_BAUD_14400,           */
/*  UART_BAUD_19200, UART_BAUD_38400, UART_BAUD_57600, UART_BAUD_115200        */
/*----------------------------------------------------------------------------*/
#define UART_BAUD_RATE		UART_BAUD_9600

/*============================================================================*/
/* Mode of Operation                                                           */
/* Datasheet: Clock Generation - Normal Async / Double Speed / Sync modes      */
/*----------------------------------------------------------------------------*/
/* Options:                                                                    */
/*  1- UART_MODE_ASYNC_NORMAL   Normal Asynchronous (U2X = 0, divisor = 16)    */
/*  2- UART_MODE_ASYNC_DOUBLE   Double Speed Async (U2X = 1, divisor = 8)      */
/*  3- UART_MODE_SYNC_MASTER    Synchronous Master (UMSEL = 1, XCK output)       */
/*  4- UART_MODE_SYNC_SLAVE     Synchronous Slave  (UMSEL = 1, XCK input)       */
/*----------------------------------------------------------------------------*/
#define UART_MODE_OF_OPERATION		UART_MODE_ASYNC_NORMAL

/*============================================================================*/
/* Synchronous Mode Options (valid only when Sync mode is selected)            */
/*----------------------------------------------------------------------------*/
/* UART_SYNC_MASTER / UART_SYNC_SLAVE - controls XCK (PB0) direction             */
#define UART_SYNC_CLOCK_SOURCE		UART_SYNC_MASTER

/* UART_SYNC_SAMPLE_RISING / UART_SYNC_SAMPLE_FALLING - UCPOL bit               */
#define UART_SYNC_CLOCK_POLARITY	UART_SYNC_SAMPLE_RISING

/*============================================================================*/
/* Frame Format (UCSRC / UCSRB - UCSZ2:0, UPM1:0, USBS)                        */
/* Datasheet: Frame Formats - 5..9 data bits, parity, 1 or 2 stop bits         */
/*----------------------------------------------------------------------------*/
/* Parity options: UART_PARITY_DISABLED, UART_PARITY_EVEN, UART_PARITY_ODD       */
#define UART_PARITY_MODE			UART_PARITY_DISABLED

/* Stop bit options: UART_STOP_BITS_1, UART_STOP_BITS_2                        */
#define UART_STOP_BIT_SELECT		UART_STOP_BITS_1

/* Data bit options: UART_DATA_BITS_5 .. UART_DATA_BITS_9                      */
#define UART_DATA_BIT_SELECT		UART_DATA_BITS_8

/*============================================================================*/
/* Multi-processor Communication Mode (UCSRA - MPCM)                           */
/* Datasheet: When set, frames with address bit (9th bit = 0) are ignored      */
/*----------------------------------------------------------------------------*/
/* Options: ENABLED / DISABLED                                                 */
#define UART_MULTI_PROCESSOR_MODE	DISABLED

/*============================================================================*/
/* Transmitter / Receiver Initial State (UCSRB - TXEN / RXEN)                  */
/*----------------------------------------------------------------------------*/
#define UART_TRANSMITTER_STATE		ENABLED
#define UART_RECEIVER_STATE			ENABLED

/*============================================================================*/
/* Interrupt Initial State (UCSRB - RXCIE / TXCIE / UDRIE)                     */
/* Datasheet: Three separate USART interrupts                                  */
/*----------------------------------------------------------------------------*/
#define UART_RX_COMPLETE_INTERRUPT		DISABLED
#define UART_TX_COMPLETE_INTERRUPT		DISABLED
#define UART_DATA_REG_EMPTY_INTERRUPT	DISABLED

/*============================================================================*/
/* Timeout for synchronous polling operations (application-dependent)          */
/*----------------------------------------------------------------------------*/
#define UART_u32TIMEOUT		500000UL

/*============================================================================*/
/* Common options for ENABLED/DISABLED                                         */
/*----------------------------------------------------------------------------*/
#ifndef ENABLED
#define ENABLED		1
#endif
#ifndef DISABLED
#define DISABLED	0
#endif

#endif /* UART_CONFIG_H_ */
