/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  HAL   		  ********************/
/**************   SWC:    DCMotor_program ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "DIO_interface.h"
#include "TIMER_register.h"

#include "DCMotor_config.h"
#include "DCMotor_private.h"
#include "DCMotor_interface.h"

/*Local helper: configure Timer0 for Fast PWM on OC0 pin*/
static void DCMotor_voidInitPwmTimer(void)
{
	/*Select Timer0 Fast PWM mode (WGM01:00 = 11)*/
	SET_BIT(TCCR0, TCCR0_WGM00);
	SET_BIT(TCCR0, TCCR0_WGM01);

	/*Set OC0 to non-inverting mode (COM01:00 = 10)*/
	CLR_BIT(TCCR0, TCCR0_COM00);
	SET_BIT(TCCR0, TCCR0_COM01);

	/*Set initial duty cycle to 0 (motor stopped)*/
	OCR0 = DCMOTOR_PWM_MIN_DUTY;

	/*Select Timer0 clock prescaler*/
#if DCMOTOR_PWM_PRESCALER == TIMER_NO_PRESCALER
	SET_BIT(TCCR0, TCCR0_CS00);
	CLR_BIT(TCCR0, TCCR0_CS01);
	CLR_BIT(TCCR0, TCCR0_CS02);
#elif DCMOTOR_PWM_PRESCALER == TIMER_PRESCALER_8
	CLR_BIT(TCCR0, TCCR0_CS00);
	SET_BIT(TCCR0, TCCR0_CS01);
	CLR_BIT(TCCR0, TCCR0_CS02);
#elif DCMOTOR_PWM_PRESCALER == TIMER_PRESCALER_64
	SET_BIT(TCCR0, TCCR0_CS00);
	SET_BIT(TCCR0, TCCR0_CS01);
	CLR_BIT(TCCR0, TCCR0_CS02);
#elif DCMOTOR_PWM_PRESCALER == TIMER_PRESCALER_256
	CLR_BIT(TCCR0, TCCR0_CS00);
	CLR_BIT(TCCR0, TCCR0_CS01);
	SET_BIT(TCCR0, TCCR0_CS02);
#elif DCMOTOR_PWM_PRESCALER == TIMER_PRESCALER_1024
	SET_BIT(TCCR0, TCCR0_CS00);
	CLR_BIT(TCCR0, TCCR0_CS01);
	SET_BIT(TCCR0, TCCR0_CS02);
#else
#error "Wrong DCMOTOR_PWM_PRESCALER configuration option"
#endif
}

void DCMotor_voidInit(void)
{
#if DCMOTOR_CONTROL_MODE == DCMOTOR_PWM_MODE
	/*Initialize Timer0 PWM and set motor speed to 0*/
	DCMotor_voidInitPwmTimer();
	DCMotor_voidSetSpeed(DCMOTOR_PWM_MIN_DUTY);
#else
	/*Initialize motor control pin as output low (motor OFF)*/
	DIO_u8SetPinValue(DCMOTOR_PORT, DCMOTOR_PIN, DIO_u8PIN_LOW);
#endif
}

void DCMotor_voidOn(void)
{
#if DCMOTOR_CONTROL_MODE == DCMOTOR_PWM_MODE
	/*Run motor at maximum configured PWM duty cycle*/
	DCMotor_voidSetSpeed(DCMOTOR_PWM_MAX_DUTY);
#else
	/*Set motor control pin HIGH*/
	DIO_u8SetPinValue(DCMOTOR_PORT, DCMOTOR_PIN, DIO_u8PIN_HIGH);
#endif
}

void DCMotor_voidOff(void)
{
#if DCMOTOR_CONTROL_MODE == DCMOTOR_PWM_MODE
	/*Stop motor by setting PWM duty cycle to 0*/
	DCMotor_voidSetSpeed(DCMOTOR_PWM_MIN_DUTY);
#else
	/*Set motor control pin LOW*/
	DIO_u8SetPinValue(DCMOTOR_PORT, DCMOTOR_PIN, DIO_u8PIN_LOW);
#endif
}

void DCMotor_voidSetSpeed(u8 Copy_u8Speed)
{
#if DCMOTOR_CONTROL_MODE == DCMOTOR_PWM_MODE
	/*Limit speed value to valid PWM range (0 - 255)*/
	if(Copy_u8Speed > DCMOTOR_PWM_MAX_DUTY)
	{
		Copy_u8Speed = DCMOTOR_PWM_MAX_DUTY;
	}

	/*Update Timer0 compare register to change motor speed*/
	OCR0 = Copy_u8Speed;
#else
	/*In DIO mode: any non-zero speed turns the motor ON, zero turns it OFF*/
	if(Copy_u8Speed > DCMOTOR_PWM_MIN_DUTY)
	{
		DIO_u8SetPinValue(DCMOTOR_PORT, DCMOTOR_PIN, DIO_u8PIN_HIGH);
	}
	else
	{
		DIO_u8SetPinValue(DCMOTOR_PORT, DCMOTOR_PIN, DIO_u8PIN_LOW);
	}
#endif
}
