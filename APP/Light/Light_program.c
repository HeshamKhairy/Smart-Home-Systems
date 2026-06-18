/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  Application       ********************/
/**************   SWC:    Light_program     ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"

#ifndef F_CPU
#define F_CPU APP_F_CPU
#endif

#include <util/delay.h>

#include "DIO_interface.h"
#include "ADC_interface.h"
#include "BIT_MATH.h"
#include "DIO_register.h"

#include "App_config.h"
#include "HMI_interface.h"

#include "Light_interface.h"

/*Local variable: stores current LED brightness level (0 - 255)*/
static u8 Light_u8CurrentBrightness = 0;

/*Local helper: ensure analog pins stay configured as inputs before ADC use*/
static void Light_voidPrepareAnalogPins(void)
{
	CLR_BIT(DDRA, APP_LDR_ADC_CHANNEL);
	CLR_BIT(DDRA, APP_LM35_ADC_CHANNEL);
}

/*Local helper: read one ADC channel with averaging*/
static u8 Light_u8ReadAdcAverage(u8 Copy_u8Channel)
{
	u8 Local_u8SampleIndex = 0;
	u8 Local_u8Reading = 0;
	u8 Local_u8Average = 0;
	u16 Local_u16Sum = 0;

	for(Local_u8SampleIndex = 0; Local_u8SampleIndex < APP_LDR_SAMPLE_COUNT; Local_u8SampleIndex++)
	{
		ADC_u8StartConversionSynch(Copy_u8Channel, &Local_u8Reading);
		Local_u16Sum += Local_u8Reading;
	}

	Local_u8Average = (u8)(Local_u16Sum / APP_LDR_SAMPLE_COUNT);

	return Local_u8Average;
}

/*Local helper: blocking software PWM burst to demonstrate brightness level*/
static void Light_voidApplyBlockingPwm(u8 Copy_u8Brightness)
{
	u16 Local_u16TimeMs;
	u16 Local_u16OnTimeUs;
	u16 Local_u16OffTimeUs;

	Local_u16OnTimeUs = ((u32)Copy_u8Brightness * APP_LED_PWM_PERIOD_US) / 255UL;
	Local_u16OffTimeUs = APP_LED_PWM_PERIOD_US - Local_u16OnTimeUs;

	for(Local_u16TimeMs = 0; Local_u16TimeMs < APP_LED_PWM_DEMO_TIME_MS; Local_u16TimeMs++)
	{
		if(Local_u16OnTimeUs > 0)
		{
			DIO_u8SetPinValue(APP_LED_PORT, APP_LED_PIN, DIO_u8PIN_HIGH);
			_delay_us(Local_u16OnTimeUs);
		}

		if(Local_u16OffTimeUs > 0)
		{
			DIO_u8SetPinValue(APP_LED_PORT, APP_LED_PIN, DIO_u8PIN_LOW);
			_delay_us(Local_u16OffTimeUs);
		}
	}
}

/*Local helper: apply LED output according to brightness level (0 - 255)*/
static void Light_voidApplyBrightness(u8 Copy_u8Brightness)
{
	Light_u8CurrentBrightness = Copy_u8Brightness;

	if(Copy_u8Brightness == 0)
	{
		DIO_u8SetPinValue(APP_LED_PORT, APP_LED_PIN, DIO_u8PIN_LOW);
	}
	else if(Copy_u8Brightness >= 255)
	{
		DIO_u8SetPinValue(APP_LED_PORT, APP_LED_PIN, DIO_u8PIN_HIGH);
	}
	else
	{
		/*Show proportional brightness briefly, then keep a stable ON/OFF state*/
		Light_voidApplyBlockingPwm(Copy_u8Brightness);

		if(Copy_u8Brightness >= APP_LED_ON_THRESHOLD)
		{
			DIO_u8SetPinValue(APP_LED_PORT, APP_LED_PIN, DIO_u8PIN_HIGH);
		}
		else
		{
			DIO_u8SetPinValue(APP_LED_PORT, APP_LED_PIN, DIO_u8PIN_LOW);
		}
	}
}

void Light_voidInit(void)
{
	Light_u8CurrentBrightness = 0;
	DIO_u8SetPinValue(APP_LED_PORT, APP_LED_PIN, DIO_u8PIN_LOW);
}

void Light_voidOn(void)
{
	Light_voidApplyBrightness(255);
	HMI_voidSendLine("Lighting ON");
}

void Light_voidOff(void)
{
	Light_voidApplyBrightness(0);
	HMI_voidSendLine("Lighting OFF");
}

void Light_voidAdjustBrightness(void)
{
	u8 Local_u8LdrReading = 0;
	u8 Local_u8BrightnessLevel = 0;

	Light_voidPrepareAnalogPins();

	/*Read ambient light from LDR on ADC0 (Pin 40 / PA0)*/
	Local_u8LdrReading = Light_u8ReadAdcAverage(APP_LDR_ADC_CHANNEL);

	/*Darker environment -> higher brightness level*/
	Local_u8BrightnessLevel = 255 - Local_u8LdrReading;

	/*Send feedback before PWM demo to avoid UART timing issues*/
	HMI_voidSendLine("Lighting brightness adjusted");

	Light_voidApplyBrightness(Local_u8BrightnessLevel);
}
