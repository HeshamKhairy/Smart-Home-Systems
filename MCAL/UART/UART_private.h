/*************************************************************/
/*************************************************************/
/**************   Author:Hisham Khairy    ********************/
/**************   Layer: MCAL   		  ********************/
/**************   SWC:   UART_Private      ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/
/*************************************************************/

#ifndef UART_PRIVATE_H_
#define UART_PRIVATE_H_

/* Driver busy/idle state (used by synchronous and asynchronous APIs) */
#define UART_IDLE	0
#define UART_BUSY	1

/* Asynchronous ISR source selection */
#define UART_TX_ASYNCH	0
#define UART_RX_ASYNCH	1

/*============================================================================*/
/* Clock / Mode of Operation (Datasheet: Clock Generation)                     */
/*----------------------------------------------------------------------------*/
#define UART_MODE_ASYNC_NORMAL		0	/* Asynchronous Normal Speed (U2X = 0) */
#define UART_MODE_ASYNC_DOUBLE		1	/* Asynchronous Double Speed (U2X = 1) */
#define UART_MODE_SYNC_MASTER		2	/* Synchronous Master (internal clock on XCK) */
#define UART_MODE_SYNC_SLAVE		3	/* Synchronous Slave (external clock on XCK) */

/* Sync Master/Slave selection for XCK pin direction */
#define UART_SYNC_SLAVE				0
#define UART_SYNC_MASTER			1

/* Sync clock polarity (UCPOL) */
#define UART_SYNC_SAMPLE_RISING		0
#define UART_SYNC_SAMPLE_FALLING	1

/*============================================================================*/
/* Frame Format Options (Datasheet: Frame Formats)                             */
/*----------------------------------------------------------------------------*/
#define UART_PARITY_DISABLED		0
#define UART_PARITY_EVEN			1
#define UART_PARITY_ODD				2

#define UART_STOP_BITS_1			0
#define UART_STOP_BITS_2			1

#define UART_DATA_BITS_5			0
#define UART_DATA_BITS_6			1
#define UART_DATA_BITS_7			2
#define UART_DATA_BITS_8			3
#define UART_DATA_BITS_9			4

/* Predefined baud rates for configuration (actual UBRR is calculated at init) */
#define UART_BAUD_2400				2400UL
#define UART_BAUD_4800				4800UL
#define UART_BAUD_9600				9600UL
#define UART_BAUD_14400				14400UL
#define UART_BAUD_19200				19200UL
#define UART_BAUD_38400				38400UL
#define UART_BAUD_57600				57600UL
#define UART_BAUD_115200			115200UL

#endif
