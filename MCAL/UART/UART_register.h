/*************************************************************/
/*************************************************************/
/**************   Author:Hisham Khairy    ********************/
/**************   Layer: MCAL   		  ********************/
/**************   SWC:   UART_Register    ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/
/*************************************************************/

#ifndef UART_REGISTER_H_
#define UART_REGISTER_H_

/* USART I/O Registers - ATmega32 Datasheet USART section */
#define UDR			*((volatile u8*)0x2C)		/* USART I/O Data Register */
#define UCSRA		*((volatile u8*)0x2B)		/* USART Control and Status Register A */
#define UCSRB		*((volatile u8*)0x2A)		/* USART Control and Status Register B */
#define UBRRL		*((volatile u8*)0x29)		/* USART Baud Rate Register Low */
#define UBRRH		*((volatile u8*)0x40)		/* USART Baud Rate Register High (URSEL must be 0) */
#define UCSRC		*((volatile u8*)0x40)		/* USART Control and Status Register C (URSEL must be 1) */

/* XCK pin is PB0 - used in Synchronous mode only */
#define DDRB		*((volatile u8*)0x17)
#define DDRB_DDB0	0

/* UCSRA bit positions */
#define UCSRA_RXC	7		/* Receive Complete */
#define UCSRA_TXC	6		/* Transmit Complete */
#define UCSRA_UDRE	5		/* USART Data Register Empty */
#define UCSRA_FE	4		/* Framing Error */
#define UCSRA_DOR	3		/* Data OverRun */
#define UCSRA_PE	2		/* Parity Error */
#define UCSRA_U2X	1		/* Double Speed Asynchronous mode */
#define UCSRA_MPCM	0		/* Multi-processor Communication mode */

/* UCSRB bit positions */
#define UCSRB_RXCIE	7		/* RX Complete Interrupt Enable */
#define UCSRB_TXCIE	6		/* TX Complete Interrupt Enable */
#define UCSRB_UDRIE	5		/* USART Data Register Empty Interrupt Enable */
#define UCSRB_RXEN	4		/* Receiver Enable */
#define UCSRB_TXEN	3		/* Transmitter Enable */
#define UCSRB_UCSZ2	2		/* Character Size bit 2 (9-bit mode) */
#define UCSRB_RXB8	1		/* Receive Data bit 8 */
#define UCSRB_TXB8	0		/* Transmit Data bit 8 */

/* UCSRC / UBRRH bit positions (shared I/O location at 0x40) */
#define UCSRC_URSEL	7		/* Must be 1 when writing UCSRC */
#define UCSRC_UMSEL	6		/* USART Mode Select: 0=Async, 1=Sync */
#define UCSRC_UPM1	5		/* Parity Mode bit 1 */
#define UCSRC_UPM0	4		/* Parity Mode bit 0 */
#define UCSRC_USBS	3		/* Stop Bit Select: 0=1 stop, 1=2 stop */
#define UCSRC_UCSZ1	2		/* Character Size bit 1 */
#define UCSRC_UCSZ0	1		/* Character Size bit 0 */
#define UCSRC_UCPOL	0		/* Clock Polarity (Sync mode only) */

#endif
