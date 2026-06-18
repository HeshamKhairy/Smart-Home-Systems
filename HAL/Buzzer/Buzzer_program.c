/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  HAL   		  ********************/
/**************   SWC:    Buzzer_program  ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"

#ifndef F_CPU
#define F_CPU BUZZER_F_CPU
#endif

#include <util/delay.h>

#include "DIO_interface.h"

#include "Buzzer_config.h"
#include "Buzzer_interface.h"

void Buzzer_voidInit(void)
{
	/*Initialize buzzer pin as output low (buzzer OFF)*/
	DIO_u8SetPinValue(BUZZER_PORT, BUZZER_PIN, DIO_u8PIN_LOW);
}

void Buzzer_voidOn(void)
{
	/*Drive buzzer pin HIGH (continuous tone for passive buzzer with external driver)*/
	DIO_u8SetPinValue(BUZZER_PORT, BUZZER_PIN, DIO_u8PIN_HIGH);
}

void Buzzer_voidOff(void)
{
	/*Drive buzzer pin LOW (stop tone)*/
	DIO_u8SetPinValue(BUZZER_PORT, BUZZER_PIN, DIO_u8PIN_LOW);
}

void Buzzer_voidPlayTone(u16 Copy_u16FrequencyHz, u16 Copy_u16DurationMs)
{
	u32 Local_u32HalfPeriodUs;
	u32 Local_u32CycleCount;
	u32 Local_u32CycleIdx;
	u8 Local_u8FrequencyValid = 0;

	/*Validate frequency range*/
	if((Copy_u16FrequencyHz >= BUZZER_MIN_FREQUENCY_HZ) &&
	   (Copy_u16FrequencyHz <= BUZZER_MAX_FREQUENCY_HZ))
	{
		Local_u8FrequencyValid = 1;
	}

	if(Local_u8FrequencyValid == 1)
	{
		/*Calculate half period of the requested frequency in microseconds*/
		Local_u32HalfPeriodUs = (1000000UL / (u32)Copy_u16FrequencyHz) / 2UL;

		/*Calculate number of full cycles needed for the requested duration*/
		Local_u32CycleCount = ((u32)Copy_u16DurationMs * 1000UL) / (Local_u32HalfPeriodUs * 2UL);

		/*Generate square wave for the calculated number of cycles*/
		for(Local_u32CycleIdx = 0; Local_u32CycleIdx < Local_u32CycleCount; Local_u32CycleIdx++)
		{
			/*Drive buzzer pin HIGH for half period*/
			DIO_u8SetPinValue(BUZZER_PORT, BUZZER_PIN, DIO_u8PIN_HIGH);
			_delay_us((u16)Local_u32HalfPeriodUs);

			/*Drive buzzer pin LOW for half period*/
			DIO_u8SetPinValue(BUZZER_PORT, BUZZER_PIN, DIO_u8PIN_LOW);
			_delay_us((u16)Local_u32HalfPeriodUs);
		}

		/*Ensure buzzer is OFF after tone finishes*/
		Buzzer_voidOff();
	}
}
