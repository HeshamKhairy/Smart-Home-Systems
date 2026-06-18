/*************************************************************/
/*************************************************************/
/**************   Author:Hisham Khairy    ********************/
/**************   Layer: MCAL   		  ********************/
/**************   SWC:   UART_Program      ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/
/*************************************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "UART_interface.h"
#include "UART_private.h"
#include "UART_config.h"
#include "UART_register.h"

/* Global variables for asynchronous operation */
static u8* UART_pu8RxData = NULL;
static void (*UART_pvRxNotificationFunc)(void) = NULL;
static void (*UART_pvTxEmptyNotificationFunc)(void) = NULL;
static void (*UART_pvTxCompleteNotificationFunc)(void) = NULL;

static u8 UART_u8AsynchMode = UART_TX_ASYNCH;
u8 UART_u8BusyState = UART_IDLE;

static u32 UART_u32CurrentBaudRate = UART_BAUD_RATE;

/* Local helper: calculate UBRR value based on selected operating mode */
static u16 UART_u16CalculateUBRR(u32 Copy_u32BaudRate)
{
	u16 Local_u16UBRR = 0;

#if UART_MODE_OF_OPERATION == UART_MODE_ASYNC_NORMAL
	/* Datasheet Eq: UBRR = (fOSC / (16 * BAUD)) - 1 */
	Local_u16UBRR = (u16)((UART_F_CPU / (16UL * Copy_u32BaudRate)) - 1UL);
#elif UART_MODE_OF_OPERATION == UART_MODE_ASYNC_DOUBLE
	/* Datasheet Eq: UBRR = (fOSC / (8 * BAUD)) - 1 */
	Local_u16UBRR = (u16)((UART_F_CPU / (8UL * Copy_u32BaudRate)) - 1UL);
#elif UART_MODE_OF_OPERATION == UART_MODE_SYNC_MASTER
	/* Datasheet Eq: UBRR = (fOSC / (2 * BAUD)) - 1 */
	Local_u16UBRR = (u16)((UART_F_CPU / (2UL * Copy_u32BaudRate)) - 1UL);
#elif UART_MODE_OF_OPERATION == UART_MODE_SYNC_SLAVE
	/* External clock on XCK - baud rate is defined by master, UBRR is not used */
	Local_u16UBRR = 0;
#else
#error "Wrong UART_MODE_OF_OPERATION configuration option"
#endif

	return Local_u16UBRR;
}

/* Local helper: write baud rate registers (UBRRH with URSEL = 0) */
static void UART_voidApplyBaudRate(u32 Copy_u32BaudRate)
{
	u16 Local_u16UBRR = UART_u16CalculateUBRR(Copy_u32BaudRate);

	/* Write UBRRH first - URSEL bit must be 0 to access UBRRH at address 0x40 */
	UBRRH = (u8)(Local_u16UBRR >> 8);
	UBRRL = (u8)Local_u16UBRR;
}

/* Local helper: configure frame format in UCSRC and UCSRB */
static void UART_voidApplyFrameFormat(void)
{
	u8 Local_u8UCSRC = 0;
	u8 Local_u8UCSRB = UCSRB;

	/* URSEL must be set to 1 before writing UCSRC (shared address with UBRRH) */
	SET_BIT(Local_u8UCSRC, UCSRC_URSEL);

	/* Select Asynchronous or Synchronous mode (UCSRC - UMSEL) */
#if UART_MODE_OF_OPERATION == UART_MODE_ASYNC_NORMAL || UART_MODE_OF_OPERATION == UART_MODE_ASYNC_DOUBLE
	CLR_BIT(Local_u8UCSRC, UCSRC_UMSEL);
#elif UART_MODE_OF_OPERATION == UART_MODE_SYNC_MASTER || UART_MODE_OF_OPERATION == UART_MODE_SYNC_SLAVE
	SET_BIT(Local_u8UCSRC, UCSRC_UMSEL);
#else
#error "Wrong UART_MODE_OF_OPERATION configuration option"
#endif

	/* Parity mode (UCSRC - UPM1:0) */
#if UART_PARITY_MODE == UART_PARITY_DISABLED
	CLR_BIT(Local_u8UCSRC, UCSRC_UPM1);
	CLR_BIT(Local_u8UCSRC, UCSRC_UPM0);
#elif UART_PARITY_MODE == UART_PARITY_EVEN
	SET_BIT(Local_u8UCSRC, UCSRC_UPM1);
	CLR_BIT(Local_u8UCSRC, UCSRC_UPM0);
#elif UART_PARITY_MODE == UART_PARITY_ODD
	SET_BIT(Local_u8UCSRC, UCSRC_UPM1);
	SET_BIT(Local_u8UCSRC, UCSRC_UPM0);
#else
#error "Wrong UART_PARITY_MODE configuration option"
#endif

	/* Stop bit select (UCSRC - USBS) */
#if UART_STOP_BIT_SELECT == UART_STOP_BITS_1
	CLR_BIT(Local_u8UCSRC, UCSRC_USBS);
#elif UART_STOP_BIT_SELECT == UART_STOP_BITS_2
	SET_BIT(Local_u8UCSRC, UCSRC_USBS);
#else
#error "Wrong UART_STOP_BIT_SELECT configuration option"
#endif

	/* Character size (UCSRC - UCSZ1:0 and UCSRB - UCSZ2) */
#if UART_DATA_BIT_SELECT == UART_DATA_BITS_5
	CLR_BIT(Local_u8UCSRC, UCSRC_UCSZ1);
	CLR_BIT(Local_u8UCSRC, UCSRC_UCSZ0);
	CLR_BIT(Local_u8UCSRB, UCSRB_UCSZ2);
#elif UART_DATA_BIT_SELECT == UART_DATA_BITS_6
	CLR_BIT(Local_u8UCSRC, UCSRC_UCSZ1);
	SET_BIT(Local_u8UCSRC, UCSRC_UCSZ0);
	CLR_BIT(Local_u8UCSRB, UCSRB_UCSZ2);
#elif UART_DATA_BIT_SELECT == UART_DATA_BITS_7
	SET_BIT(Local_u8UCSRC, UCSRC_UCSZ1);
	CLR_BIT(Local_u8UCSRC, UCSRC_UCSZ0);
	CLR_BIT(Local_u8UCSRB, UCSRB_UCSZ2);
#elif UART_DATA_BIT_SELECT == UART_DATA_BITS_8
	SET_BIT(Local_u8UCSRC, UCSRC_UCSZ1);
	SET_BIT(Local_u8UCSRC, UCSRC_UCSZ0);
	CLR_BIT(Local_u8UCSRB, UCSRB_UCSZ2);
#elif UART_DATA_BIT_SELECT == UART_DATA_BITS_9
	SET_BIT(Local_u8UCSRC, UCSRC_UCSZ1);
	SET_BIT(Local_u8UCSRC, UCSRC_UCSZ0);
	SET_BIT(Local_u8UCSRB, UCSRB_UCSZ2);
#else
#error "Wrong UART_DATA_BIT_SELECT configuration option"
#endif

	/* Clock polarity in synchronous mode (UCSRC - UCPOL) */
#if UART_SYNC_CLOCK_POLARITY == UART_SYNC_SAMPLE_RISING
	CLR_BIT(Local_u8UCSRC, UCSRC_UCPOL);
#elif UART_SYNC_CLOCK_POLARITY == UART_SYNC_SAMPLE_FALLING
	SET_BIT(Local_u8UCSRC, UCSRC_UCPOL);
#else
#error "Wrong UART_SYNC_CLOCK_POLARITY configuration option"
#endif

	UCSRC = Local_u8UCSRC;
	UCSRB = (UCSRB & 0xFB) | (Local_u8UCSRB & (1 << UCSRB_UCSZ2));
}

void UART_voidInit(void)
{
	/* Step 1: Configure baud rate generator (skip for Sync Slave - external clock) */
#if UART_MODE_OF_OPERATION != UART_MODE_SYNC_SLAVE
	UART_voidApplyBaudRate(UART_u32CurrentBaudRate);
#endif

	/* Step 2: Configure frame format (mode, parity, stop bits, data bits) */
	UART_voidApplyFrameFormat();

	/* Step 3: Configure UCSRA flags - Double Speed and Multi-processor mode */
#if UART_MODE_OF_OPERATION == UART_MODE_ASYNC_DOUBLE
	SET_BIT(UCSRA, UCSRA_U2X);
#else
	CLR_BIT(UCSRA, UCSRA_U2X);
#endif

#if UART_MULTI_PROCESSOR_MODE == ENABLED
	SET_BIT(UCSRA, UCSRA_MPCM);
#else
	CLR_BIT(UCSRA, UCSRA_MPCM);
#endif

	/* Step 4: Configure XCK pin direction for synchronous operation (PB0) */
#if UART_MODE_OF_OPERATION == UART_MODE_SYNC_MASTER
	SET_BIT(DDRB, DDRB_DDB0);		/* XCK as output in Sync Master mode */
#elif UART_MODE_OF_OPERATION == UART_MODE_SYNC_SLAVE
	CLR_BIT(DDRB, DDRB_DDB0);		/* XCK as input in Sync Slave mode */
#endif

	/* Step 5: Enable Transmitter / Receiver (UCSRB - TXEN / RXEN) */
#if UART_TRANSMITTER_STATE == ENABLED
	SET_BIT(UCSRB, UCSRB_TXEN);
#else
	CLR_BIT(UCSRB, UCSRB_TXEN);
#endif

#if UART_RECEIVER_STATE == ENABLED
	SET_BIT(UCSRB, UCSRB_RXEN);
#else
	CLR_BIT(UCSRB, UCSRB_RXEN);
#endif

	/* Step 6: Set initial interrupt enable state (UCSRB - RXCIE / TXCIE / UDRIE) */
#if UART_RX_COMPLETE_INTERRUPT == ENABLED
	SET_BIT(UCSRB, UCSRB_RXCIE);
#else
	CLR_BIT(UCSRB, UCSRB_RXCIE);
#endif

#if UART_TX_COMPLETE_INTERRUPT == ENABLED
	SET_BIT(UCSRB, UCSRB_TXCIE);
#else
	CLR_BIT(UCSRB, UCSRB_TXCIE);
#endif

#if UART_DATA_REG_EMPTY_INTERRUPT == ENABLED
	SET_BIT(UCSRB, UCSRB_UDRIE);
#else
	CLR_BIT(UCSRB, UCSRB_UDRIE);
#endif
}

void UART_voidFlushRx(void)
{
	volatile u8 Local_u8DummyData = 0;

	/*Discard any pending bytes in the UART receive buffer*/
	while(GET_BIT(UCSRA, UCSRA_RXC) == 1)
	{
		Local_u8DummyData = UDR;
	}

	(void)Local_u8DummyData;
}

u8 UART_u8SetBaudRate(u32 Copy_u32BaudRate)
{
	u8 Local_u8ErrorState = OK;

	if(Copy_u32BaudRate == 0)
	{
		Local_u8ErrorState = NOK;
	}
	else
	{
		UART_u32CurrentBaudRate = Copy_u32BaudRate;

#if UART_MODE_OF_OPERATION != UART_MODE_SYNC_SLAVE
		UART_voidApplyBaudRate(UART_u32CurrentBaudRate);
#endif
	}

	return Local_u8ErrorState;
}

u8 UART_u8TransmitSynch(u8 Copy_u8Data)
{
	u32 Local_u32Counter = 0;
	u8 Local_u8ErrorState = OK;

	if(UART_u8BusyState == UART_IDLE)
	{
		/* Mark driver as busy during synchronous transmission */
		UART_u8BusyState = UART_BUSY;

		/* Wait until transmit buffer is empty (UCSRA - UDRE) */
		while((GET_BIT(UCSRA, UCSRA_UDRE) == 0) && (Local_u32Counter != UART_u32TIMEOUT))
		{
			Local_u32Counter++;
		}

		if(Local_u32Counter == UART_u32TIMEOUT)
		{
			Local_u8ErrorState = NOK;
		}
		else
		{
			/* Load data into UDR - transmission starts automatically */
			UDR = Copy_u8Data;
		}

		/* Return driver to idle state */
		UART_u8BusyState = UART_IDLE;
	}
	else
	{
		Local_u8ErrorState = BUSY_FUNC;
	}

	return Local_u8ErrorState;
}

u8 UART_u8ReceiveSynch(u8* Copy_pu8Data)
{
	u32 Local_u32Counter = 0;
	u8 Local_u8ErrorState = OK;
	u8 Local_u8Status = 0;

	if(UART_u8BusyState == UART_IDLE)
	{
		if(Copy_pu8Data == NULL)
		{
			Local_u8ErrorState = NULL_POINTER;
		}
		else
		{
			UART_u8BusyState = UART_BUSY;

			/* Wait until a complete frame is received (UCSRA - RXC) */
			while((GET_BIT(UCSRA, UCSRA_RXC) == 0) && (Local_u32Counter != UART_u32TIMEOUT))
			{
				Local_u32Counter++;
			}

			if(Local_u32Counter == UART_u32TIMEOUT)
			{
				Local_u8ErrorState = NOK;
			}
			else
			{
				/* Read status before UDR to preserve error flags (Datasheet note) */
				Local_u8Status = UCSRA;

				/* Read received byte - reading UDR clears RXC flag */
				*Copy_pu8Data = UDR;

				/* Check framing / parity / overrun errors */
				if((Local_u8Status & ((1 << UCSRA_FE) | (1 << UCSRA_DOR) | (1 << UCSRA_PE))) != 0)
				{
					Local_u8ErrorState = NOK;
				}
			}

			UART_u8BusyState = UART_IDLE;
		}
	}
	else
	{
		Local_u8ErrorState = BUSY_FUNC;
	}

	return Local_u8ErrorState;
}

u8 UART_u8Transmit9BitSynch(u16 Copy_u16Data)
{
	u32 Local_u32Counter = 0;
	u8 Local_u8ErrorState = OK;

	if(UART_u8BusyState == UART_IDLE)
	{
		UART_u8BusyState = UART_BUSY;

		/* Set the 9th bit in TXB8 before writing UDR (Datasheet: 9-bit transmission) */
		if(Copy_u16Data & 0x0100)
		{
			SET_BIT(UCSRB, UCSRB_TXB8);
		}
		else
		{
			CLR_BIT(UCSRB, UCSRB_TXB8);
		}

		while((GET_BIT(UCSRA, UCSRA_UDRE) == 0) && (Local_u32Counter != UART_u32TIMEOUT))
		{
			Local_u32Counter++;
		}

		if(Local_u32Counter == UART_u32TIMEOUT)
		{
			Local_u8ErrorState = NOK;
		}
		else
		{
			UDR = (u8)Copy_u16Data;
		}

		UART_u8BusyState = UART_IDLE;
	}
	else
	{
		Local_u8ErrorState = BUSY_FUNC;
	}

	return Local_u8ErrorState;
}

u8 UART_u8Receive9BitSynch(u16* Copy_pu16Data)
{
	u32 Local_u32Counter = 0;
	u8 Local_u8ErrorState = OK;
	u8 Local_u8Status = 0;
	u8 Local_u8UCSRB = 0;
	u8 Local_u8Data = 0;

	if(UART_u8BusyState == UART_IDLE)
	{
		if(Copy_pu16Data == NULL)
		{
			Local_u8ErrorState = NULL_POINTER;
		}
		else
		{
			UART_u8BusyState = UART_BUSY;

			while((GET_BIT(UCSRA, UCSRA_RXC) == 0) && (Local_u32Counter != UART_u32TIMEOUT))
			{
				Local_u32Counter++;
			}

			if(Local_u32Counter == UART_u32TIMEOUT)
			{
				Local_u8ErrorState = NOK;
			}
			else
			{
				/* Read UCSRA, UCSRB, then UDR in this order (Datasheet requirement) */
				Local_u8Status = UCSRA;
				Local_u8UCSRB = UCSRB;
				Local_u8Data = UDR;

				if((Local_u8Status & ((1 << UCSRA_FE) | (1 << UCSRA_DOR) | (1 << UCSRA_PE))) != 0)
				{
					Local_u8ErrorState = NOK;
				}
				else
				{
					*Copy_pu16Data = Local_u8Data;
					if(GET_BIT(Local_u8UCSRB, UCSRB_RXB8))
					{
						*Copy_pu16Data |= 0x0100;
					}
				}
			}

			UART_u8BusyState = UART_IDLE;
		}
	}
	else
	{
		Local_u8ErrorState = BUSY_FUNC;
	}

	return Local_u8ErrorState;
}

u8 UART_u8TransmitAsynch(u8 Copy_u8Data, void(*Copy_pvNotificationFunc)(void))
{
	u32 Local_u32Counter = 0;
	u8 Local_u8ErrorState = OK;

	if(UART_u8BusyState == UART_IDLE)
	{
		if(Copy_pvNotificationFunc == NULL)
		{
			Local_u8ErrorState = NULL_POINTER;
		}
		else
		{
			UART_u8BusyState = UART_BUSY;
			UART_u8AsynchMode = UART_TX_ASYNCH;
			UART_pvTxCompleteNotificationFunc = Copy_pvNotificationFunc;

			/* Wait until transmit buffer is empty before loading UDR */
			while((GET_BIT(UCSRA, UCSRA_UDRE) == 0) && (Local_u32Counter != UART_u32TIMEOUT))
			{
				Local_u32Counter++;
			}

			if(Local_u32Counter == UART_u32TIMEOUT)
			{
				UART_u8BusyState = UART_IDLE;
				Local_u8ErrorState = NOK;
			}
			else
			{
				/* Load data and wait for TX Complete interrupt (entire frame sent) */
				UDR = Copy_u8Data;
				SET_BIT(UCSRB, UCSRB_TXCIE);
			}
		}
	}
	else
	{
		Local_u8ErrorState = BUSY_FUNC;
	}

	return Local_u8ErrorState;
}

u8 UART_u8ReceiveAsynch(u8* Copy_pu8Data, void(*Copy_pvNotificationFunc)(void))
{
	u8 Local_u8ErrorState = OK;

	if(UART_u8BusyState == UART_IDLE)
	{
		if((Copy_pu8Data == NULL) || (Copy_pvNotificationFunc == NULL))
		{
			Local_u8ErrorState = NULL_POINTER;
		}
		else
		{
			UART_u8BusyState = UART_BUSY;
			UART_u8AsynchMode = UART_RX_ASYNCH;
			UART_pu8RxData = Copy_pu8Data;
			UART_pvRxNotificationFunc = Copy_pvNotificationFunc;

			/* Enable Receive Complete interrupt (UCSRB - RXCIE) */
			SET_BIT(UCSRB, UCSRB_RXCIE);
		}
	}
	else
	{
		Local_u8ErrorState = BUSY_FUNC;
	}

	return Local_u8ErrorState;
}

u8 UART_u8TransmitStringSynch(u8* Copy_pu8String)
{
	u8 Local_u8ErrorState = OK;
	u8 Local_u8Index = 0;
	u8 Local_u8TransmitDone = 0;

	if(Copy_pu8String == NULL)
	{
		Local_u8ErrorState = NULL_POINTER;
	}
	else
	{
		while((Copy_pu8String[Local_u8Index] != '\0') && (Local_u8TransmitDone == 0))
		{
			Local_u8ErrorState = UART_u8TransmitSynch(Copy_pu8String[Local_u8Index]);

			if(Local_u8ErrorState != OK)
			{
				Local_u8TransmitDone = 1;
			}
			else
			{
				Local_u8Index++;
			}
		}
	}

	return Local_u8ErrorState;
}

u8 UART_u8SetRxCompleteCallBack(void(*Copy_pvCallBackFunc)(void))
{
	u8 Local_u8ErrorState = OK;

	if(Copy_pvCallBackFunc != NULL)
	{
		UART_pvRxNotificationFunc = Copy_pvCallBackFunc;
	}
	else
	{
		Local_u8ErrorState = NULL_POINTER;
	}

	return Local_u8ErrorState;
}

u8 UART_u8SetTxCompleteCallBack(void(*Copy_pvCallBackFunc)(void))
{
	u8 Local_u8ErrorState = OK;

	if(Copy_pvCallBackFunc != NULL)
	{
		UART_pvTxCompleteNotificationFunc = Copy_pvCallBackFunc;
	}
	else
	{
		Local_u8ErrorState = NULL_POINTER;
	}

	return Local_u8ErrorState;
}

u8 UART_u8SetDataRegEmptyCallBack(void(*Copy_pvCallBackFunc)(void))
{
	u8 Local_u8ErrorState = OK;

	if(Copy_pvCallBackFunc != NULL)
	{
		UART_pvTxEmptyNotificationFunc = Copy_pvCallBackFunc;
	}
	else
	{
		Local_u8ErrorState = NULL_POINTER;
	}

	return Local_u8ErrorState;
}

u8 UART_u8EnableRxInterrupt(void)
{
	u8 Local_u8ErrorState = OK;

	SET_BIT(UCSRB, UCSRB_RXCIE);

	return Local_u8ErrorState;
}

u8 UART_u8DisableRxInterrupt(void)
{
	u8 Local_u8ErrorState = OK;

	CLR_BIT(UCSRB, UCSRB_RXCIE);

	return Local_u8ErrorState;
}

u8 UART_u8EnableTxCompleteInterrupt(void)
{
	u8 Local_u8ErrorState = OK;

	SET_BIT(UCSRB, UCSRB_TXCIE);

	return Local_u8ErrorState;
}

u8 UART_u8DisableTxCompleteInterrupt(void)
{
	u8 Local_u8ErrorState = OK;

	CLR_BIT(UCSRB, UCSRB_TXCIE);

	return Local_u8ErrorState;
}

u8 UART_u8EnableDataRegEmptyInterrupt(void)
{
	u8 Local_u8ErrorState = OK;

	SET_BIT(UCSRB, UCSRB_UDRIE);

	return Local_u8ErrorState;
}

u8 UART_u8DisableDataRegEmptyInterrupt(void)
{
	u8 Local_u8ErrorState = OK;

	CLR_BIT(UCSRB, UCSRB_UDRIE);

	return Local_u8ErrorState;
}

/* ISR: USART Receive Complete - Vector 13 (ATmega32) */
void __vector_13(void) __attribute__((signal));
void __vector_13(void)
{
	if(UART_u8AsynchMode == UART_RX_ASYNCH)
	{
		if(UART_pu8RxData != NULL)
		{
			/* Read received data - reading UDR clears RXC flag */
			*UART_pu8RxData = UDR;
		}
		else
		{
			/* Flush UDR if no buffer was registered */
			(void)UDR;
		}

		UART_u8BusyState = UART_IDLE;

		if(UART_pvRxNotificationFunc != NULL)
		{
			UART_pvRxNotificationFunc();
		}

		/* Disable RX interrupt until a new asynchronous reception is requested */
		CLR_BIT(UCSRB, UCSRB_RXCIE);
	}
	else if(UART_pvRxNotificationFunc != NULL)
	{
		(void)UDR;
		UART_pvRxNotificationFunc();
	}
}

/* ISR: USART Data Register Empty - Vector 14 (ATmega32) */
void __vector_14(void) __attribute__((signal));
void __vector_14(void)
{
	/* Used when UDRIE is enabled for continuous / buffer-based transmission */
	if(UART_pvTxEmptyNotificationFunc != NULL)
	{
		UART_pvTxEmptyNotificationFunc();
	}
}

/* ISR: USART Transmit Complete - Vector 15 (ATmega32) */
void __vector_15(void) __attribute__((signal));
void __vector_15(void)
{
	if(UART_u8AsynchMode == UART_TX_ASYNCH)
	{
		/* Entire frame has been shifted out (UCSRA - TXC) */
		UART_u8BusyState = UART_IDLE;

		if(UART_pvTxCompleteNotificationFunc != NULL)
		{
			UART_pvTxCompleteNotificationFunc();
		}

		/* Disable TX Complete interrupt until a new asynchronous transmission is requested */
		CLR_BIT(UCSRB, UCSRB_TXCIE);
	}
	else if(UART_pvTxCompleteNotificationFunc != NULL)
	{
		UART_pvTxCompleteNotificationFunc();
	}
}
