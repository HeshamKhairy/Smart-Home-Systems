/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  Application       ********************/
/**************   SWC:    Fan_program       ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"

#include "ADC_interface.h"
#include "DCMotor_interface.h"

#include "App_config.h"
#include "HMI_interface.h"

#include "Fan_interface.h"

/*Local helper: convert LM35 ADC reading to temperature in Celsius (8-bit left adjust)*/
static u8 Fan_u8ReadTemperature(void)
{
	u8 Local_u8AdcReading = 0;
	u8 Local_u8Temperature = 0;

	/*Read LM35 sensor through ADC*/
	ADC_u8StartConversionSynch(APP_LM35_ADC_CHANNEL, &Local_u8AdcReading);

	/*LM35: 10 mV/C -> Temp = ADC * 500 / 256 (with 5V reference, 8-bit result)*/
	Local_u8Temperature = (u8)((Local_u8AdcReading * 500UL) / 256UL);

	return Local_u8Temperature;
}

/*Local helper: map temperature value to fan PWM speed*/
static u8 Fan_u8MapTempToSpeed(u8 Copy_u8Temperature)
{
	u8 Local_u8Speed = APP_FAN_SPEED_MIN;

	if(Copy_u8Temperature <= APP_FAN_TEMP_MIN_C)
	{
		Local_u8Speed = APP_FAN_SPEED_MIN;
	}
	else if(Copy_u8Temperature >= APP_FAN_TEMP_MAX_C)
	{
		Local_u8Speed = APP_FAN_SPEED_MAX;
	}
	else
	{
		/*Linear mapping between min and max temperature range*/
		Local_u8Speed = (u8)(APP_FAN_SPEED_MIN +
				((u32)(Copy_u8Temperature - APP_FAN_TEMP_MIN_C) *
				 (APP_FAN_SPEED_MAX - APP_FAN_SPEED_MIN) /
				 (APP_FAN_TEMP_MAX_C - APP_FAN_TEMP_MIN_C)));
	}

	return Local_u8Speed;
}

void Fan_voidInit(void)
{
	/*Ensure fan is stopped at startup*/
	DCMotor_voidOff();
}

void Fan_voidOn(void)
{
	/*Run fan at maximum speed*/
	DCMotor_voidOn();
	HMI_voidSendLine("Fan ON");
}

void Fan_voidOff(void)
{
	/*Stop fan motor*/
	DCMotor_voidOff();
	HMI_voidSendLine("Fan OFF");
}

void Fan_voidAdjustSpeed(void)
{
	u8 Local_u8Temperature = 0;
	u8 Local_u8FanSpeed = 0;

	/*Read current temperature from LM35 sensor*/
	Local_u8Temperature = Fan_u8ReadTemperature();

	/*Calculate fan speed based on temperature*/
	Local_u8FanSpeed = Fan_u8MapTempToSpeed(Local_u8Temperature);

	/*Apply calculated speed to DC motor*/
	DCMotor_voidSetSpeed(Local_u8FanSpeed);

	HMI_voidSendLine("Fan speed adjusted");
}
