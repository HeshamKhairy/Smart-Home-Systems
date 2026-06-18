/*************************************************************/
/*************************************************************/
/**************   Author:Hisham Khairy    ********************/
/**************   Layer: MCAL   		  ********************/
/**************   SWC:   ADC_Program      ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/
/*************************************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#ifndef F_CPU
#define F_CPU 8000000UL
#endif

#include <util/delay.h>

#include "ADC_interface.h"
#include "ADC_private.h"
#include "ADC_config.h"
#include "ADC_register.h"

static u8* ADC_pu8Reading = NULL;
static void (*ADC_pvCallBackNotificationFunc)(void) = NULL;

static u8* ADC_pu8ChainChannelArr = NULL;		/* Chain channel list */
static u8* ADC_pu8ChainResultArr = NULL;		/* Chain result buffer */
static u8  ADC_u8ChainSize = 0;				/* Number of channels in the chain */
static u8  ADC_u8ChainIndex = 0;				/* Current channel index in the chain */
static void (*ADC_pvChainNotificationFunc)(void) = NULL;

static u8 ADC_u8AsynchMode = SINGLE_CHANNEL_ASYNCH;

u8 ADC_u8BusyState = IDLE;

/* Wait for one conversion to finish and read the result */
static u8 ADC_u8WaitAndReadResult(u8* Copy_pu8Reading)
{
	u32 Local_u32Counter = 0;
	u8 Local_u8ErrorState = OK;

	SET_BIT(ADCSRA, ADCSRA_ADSC);

	while((GET_BIT(ADCSRA, ADCSRA_ADIF) == 0) && (Local_u32Counter != ADC_u32TIMEOUT))
	{
		Local_u32Counter++;
	}

	if(Local_u32Counter == ADC_u32TIMEOUT)
	{
		Local_u8ErrorState = NOK;
	}
	else
	{
		CLR_BIT(ADCSRA, ADCSRA_ADIF);

		/* Read ADCL first, then ADCH (required by AVR hardware) */
#if (ADC_RESULT_ADJUST == LEFT_ADJUST)
		(void)ADCL;
		*Copy_pu8Reading = ADCH;
#else
		{
			u16 Local_u16Result = ADCL | ((u16)ADCH << 8);

			/* Convert 10-bit reading to 8-bit value */
			*Copy_pu8Reading = (u8)(Local_u16Result >> 2);
		}
#endif
	}

	return Local_u8ErrorState;
}

void ADC_voidInit(void)
{
	/* Select AVCC as voltage reference */
	ADMUX = 0;
	SET_BIT(ADMUX, ADMUX_REFS0);

	/* Select result adjustment mode from configuration file */
	if(ADC_RESULT_ADJUST == LEFT_ADJUST)
		SET_BIT(ADMUX, ADMUX_ADLAR);
	else
		CLR_BIT(ADMUX, ADMUX_ADLAR);

	/* Set ADC prescaler from configuration file */
	ADCSRA = (ADCSRA & 0xF8) | ADC_PRESCALER;

	/* Enable or disable auto trigger from configuration file */
	if(ADC_AUTO_TRIGGER == ENABLED)
		SET_BIT(ADCSRA, ADCSRA_ADATE);
	else
		CLR_BIT(ADCSRA, ADCSRA_ADATE);

	/* Enable or disable ADC interrupt from configuration file */
	if(ADC_INTERRUPT_INITIAL_STATE == ENABLED)
		SET_BIT(ADCSRA, ADCSRA_ADIE);
	else
		CLR_BIT(ADCSRA, ADCSRA_ADIE);

	/* Enable or disable ADC module from configuration file */
	if(ADC_INITIAL_STATE == ENABLED)
		SET_BIT(ADCSRA, ADCSRA_ADEN);
	else
		CLR_BIT(ADCSRA, ADCSRA_ADEN);

	/* Wait until the analog circuit becomes stable */
	_delay_us(200);

	/* Ignore the first reading after enabling the ADC */
	SET_BIT(ADCSRA, ADCSRA_ADSC);
	while(GET_BIT(ADCSRA, ADCSRA_ADIF) == 0);
	CLR_BIT(ADCSRA, ADCSRA_ADIF);
	(void)ADCL;
	(void)ADCH;
}

u8 ADC_u8StartConversionSynch(u8 Copy_u8Channel, u8* Copy_pu8Reading)
{
	u8 Local_u8DummyReading = 0;
	u8 Local_u8ErrorState = OK;

	if(ADC_u8BusyState==IDLE)
	{
		ADC_u8BusyState = BUSY;

		/* Select ADC channel */
		ADMUX &= 0b11100000;
		ADMUX |= Copy_u8Channel;

		/* Wait until the new channel becomes stable */
		_delay_us(100);

		/* Ignore the first sample after channel change */
		Local_u8ErrorState = ADC_u8WaitAndReadResult(&Local_u8DummyReading);

		if(Local_u8ErrorState == OK)
		{
			/* Read the valid sample */
			Local_u8ErrorState = ADC_u8WaitAndReadResult(Copy_pu8Reading);
		}

		ADC_u8BusyState = IDLE;
	}
	else
	{
		Local_u8ErrorState = BUSY_FUNC;
	}

	return Local_u8ErrorState;
}

u8 ADC_u8StartConversionAsynch(u8 Copy_u8Channel, u8* Copy_pu8Reading, void(*Copy_pvNotificationFunc)(void))
{
	u8 Local_u8ErrorState=OK;
	if(ADC_u8BusyState==IDLE)
	{
		if((Copy_pu8Reading == NULL) || (Copy_pvNotificationFunc == NULL))
		{
			Local_u8ErrorState = NULL_POINTER;
		}
		else
		{
			ADC_u8BusyState = BUSY;
			ADC_u8AsynchMode = SINGLE_CHANNEL_ASYNCH;
			ADC_pu8Reading = Copy_pu8Reading;
			ADC_pvCallBackNotificationFunc = Copy_pvNotificationFunc;

			/* Select ADC channel */
			ADMUX &= 0b11100000;
			ADMUX |= Copy_u8Channel;

			/* Start conversion and enable interrupt */
			SET_BIT(ADCSRA,ADCSRA_ADSC);
			SET_BIT(ADCSRA,ADCSRA_ADIE);
		}
	}
	else
	{
		Local_u8ErrorState = BUSY_FUNC;
	}

	return Local_u8ErrorState;
}

u8 ADC_u8StartChainConversionAsynch(ADC_Chain_t* Copy_pChain)
{
	u8 Local_u8ErrorState = OK;

	if(ADC_u8BusyState == IDLE)
	{
		if((Copy_pChain == NULL) || (Copy_pChain->ChannelArr == NULL) || (Copy_pChain->ResultArr == NULL) || (Copy_pChain->ChainSize == 0) || (Copy_pChain->NotificationFunc == NULL))
		{
			Local_u8ErrorState = NULL_POINTER;
		}
		else
		{
			ADC_u8BusyState = BUSY;
			ADC_u8AsynchMode = CHAIN_ASYNCH;
			ADC_pu8ChainChannelArr = Copy_pChain->ChannelArr;
			ADC_pu8ChainResultArr  = Copy_pChain->ResultArr;
			ADC_u8ChainSize        = Copy_pChain->ChainSize;
			ADC_pvChainNotificationFunc = Copy_pChain->NotificationFunc;
			ADC_u8ChainIndex = 0;

			/* Select first channel in the chain */
			ADMUX &= 0b11100000;
			ADMUX |= ADC_pu8ChainChannelArr[ADC_u8ChainIndex];

			/* Start conversion and enable interrupt */
			SET_BIT(ADCSRA,ADCSRA_ADSC);
			SET_BIT(ADCSRA,ADCSRA_ADIE);
		}
	}
	else
	{
		Local_u8ErrorState = BUSY_FUNC;
	}

	return Local_u8ErrorState;
}

void __vector_16 (void) __attribute__((signal));
void __vector_16 (void)
{
	if(ADC_u8AsynchMode == SINGLE_CHANNEL_ASYNCH)
	{
		/* Store conversion result */
		(void)ADCL;
		*ADC_pu8Reading = ADCH;

		ADC_u8BusyState = IDLE;
		ADC_pvCallBackNotificationFunc();
		CLR_BIT(ADCSRA,ADCSRA_ADIE);
	}
	else if(ADC_u8AsynchMode == CHAIN_ASYNCH)
	{
		/* Store current channel result */
		(void)ADCL;
		ADC_pu8ChainResultArr[ADC_u8ChainIndex] = ADCH;

		ADC_u8ChainIndex++;

		if(ADC_u8ChainIndex == ADC_u8ChainSize)
		{
			/* All channels in the chain are converted */
			ADC_u8BusyState = IDLE;
			CLR_BIT(ADCSRA,ADCSRA_ADIE);

			if(ADC_pvChainNotificationFunc != NULL)
			{
				ADC_pvChainNotificationFunc();
			}
		}
		else
		{
			/* Convert next channel in the chain */
			ADMUX &= 0b11100000;
			ADMUX |= ADC_pu8ChainChannelArr[ADC_u8ChainIndex];
			SET_BIT(ADCSRA,ADCSRA_ADSC);
		}
	}
}
