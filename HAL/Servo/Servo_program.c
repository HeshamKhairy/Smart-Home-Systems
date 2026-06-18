/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  HAL   		  ********************/
/**************   SWC:    Servo_program     ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "DIO_interface.h"
#include "DIO_register.h"
#include "TIMER_register.h"

#include "Servo_config.h"
#include "Servo_private.h"
#include "Servo_interface.h"

/*Local helper: convert pulse width in microseconds to Timer1 compare value*/
static u16 Servo_u16PulseUsToTicks(u16 Copy_u16PulseWidthUs)
{
	u16 Local_u16Ticks = 0;

	Local_u16Ticks = (u16)(Copy_u16PulseWidthUs * SERVO_TIMER_TICKS_PER_US);

	return Local_u16Ticks;
}

/*Local helper: configure Timer1 for Fast PWM mode with ICR1 as TOP (Mode 14)*/
static void Servo_voidInitTimer(void)
{
	/*Fast PWM mode 14, TOP = ICR1 (WGM13:0 = 1110)*/
	CLR_BIT(TCCR1A, TCCR1A_WGM10);
	SET_BIT(TCCR1A, TCCR1A_WGM11);
	SET_BIT(TCCR1B, TCCR1B_WGM12);
	SET_BIT(TCCR1B, TCCR1B_WGM13);

	/*Non-inverting mode on OC1A (COM1A1:0 = 10)*/
	SET_BIT(TCCR1A, TCCR1A_COM1A1);
	CLR_BIT(TCCR1A, TCCR1A_COM1A0);

	/*Set PWM frame period (50 Hz for standard servo)*/
	ICR1 = SERVO_PWM_TOP_VALUE;

	/*Select Timer1 prescaler*/
#if SERVO_TIMER_PRESCALER == SERVO_PRESCALER_8
	CLR_BIT(TCCR1B, TCCR1B_CS12);
	SET_BIT(TCCR1B, TCCR1B_CS11);
	CLR_BIT(TCCR1B, TCCR1B_CS10);
#elif SERVO_TIMER_PRESCALER == SERVO_PRESCALER_64
	CLR_BIT(TCCR1B, TCCR1B_CS12);
	SET_BIT(TCCR1B, TCCR1B_CS11);
	SET_BIT(TCCR1B, TCCR1B_CS10);
#else
#error "Wrong SERVO_TIMER_PRESCALER configuration option"
#endif
}

void Servo_voidInit(void)
{
	/*Configure Timer1 to generate 50 Hz servo PWM signal on OC1A*/
	Servo_voidInitTimer();

	/*Ensure OC1A pin (PD5) is configured as output*/
	SET_BIT(DDRD, SERVO_OC1A_PIN);

	/*Move servo to initial position*/
	Servo_voidSetAngle(SERVO_INIT_ANGLE);
}

void Servo_voidSetAngle(u8 Copy_u8Angle)
{
	u16 Local_u16PulseWidthUs;
	u32 Local_u32PulseRangeUs;

	/*Limit angle to valid range*/
	if(Copy_u8Angle > SERVO_MAX_ANGLE)
	{
		Copy_u8Angle = SERVO_MAX_ANGLE;
	}

	/*Map angle (0-180) to pulse width (1000-2000 us)*/
	Local_u32PulseRangeUs = (u32)(SERVO_MAX_PULSE_US - SERVO_MIN_PULSE_US);
	Local_u16PulseWidthUs = (u16)(SERVO_MIN_PULSE_US +
			((u32)Copy_u8Angle * Local_u32PulseRangeUs / SERVO_MAX_ANGLE));

	/*Apply calculated pulse width to servo signal pin*/
	Servo_voidSetPulseWidth(Local_u16PulseWidthUs);
}

void Servo_voidSetPulseWidth(u16 Copy_u16PulseWidthUs)
{
	u16 Local_u16CompareValue;

	/*Limit pulse width to valid servo range*/
	if(Copy_u16PulseWidthUs < SERVO_MIN_PULSE_US)
	{
		Copy_u16PulseWidthUs = SERVO_MIN_PULSE_US;
	}
	else if(Copy_u16PulseWidthUs > SERVO_MAX_PULSE_US)
	{
		Copy_u16PulseWidthUs = SERVO_MAX_PULSE_US;
	}

	/*Convert pulse width to Timer1 compare register value*/
	Local_u16CompareValue = Servo_u16PulseUsToTicks(Copy_u16PulseWidthUs);

	/*Update OC1A compare value to change servo position*/
	OCR1A = Local_u16CompareValue;
}
