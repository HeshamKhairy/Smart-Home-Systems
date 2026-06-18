/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  HAL   		  ********************/
/**************   SWC:    DCMotor_config  ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#ifndef DCMOTOR_CONFIG_H_
#define DCMOTOR_CONFIG_H_

/*============================================================================*/
/* Motor control mode selection                                               */
/*----------------------------------------------------------------------------*/
/* Options:                                                                    */
/*  DCMOTOR_DIO_MODE  -> Simple ON/OFF control using one DIO pin              */
/*  DCMOTOR_PWM_MODE  -> Speed control using Timer0 Fast PWM on OC0 pin (PB3)   */
/*----------------------------------------------------------------------------*/
#define DCMOTOR_CONTROL_MODE		DCMOTOR_PWM_MODE

#define DCMOTOR_DIO_MODE			0
#define DCMOTOR_PWM_MODE			1

/*============================================================================*/
/* Motor pin configuration                                                    */
/*----------------------------------------------------------------------------*/
/* In DIO mode  : any output pin can be used                                   */
/* In PWM mode  : pin must be OC0 (PORTB - PIN3) for hardware PWM              */
/*----------------------------------------------------------------------------*/
#define DCMOTOR_PORT					DIO_u8PORTB
#define DCMOTOR_PIN						DIO_u8PIN3

/*============================================================================*/
/* PWM speed configuration (valid only in PWM mode)                           */
/*----------------------------------------------------------------------------*/
#define DCMOTOR_PWM_MAX_DUTY			255
#define DCMOTOR_PWM_MIN_DUTY			0

/*Timer0 prescaler used for motor PWM generation*/
#define DCMOTOR_PWM_PRESCALER			TIMER_PRESCALER_64

/*Timer0 prescaler options (must match MCAL timer definitions)*/
#define TIMER_NO_CLOCK_SOURCE			0
#define TIMER_NO_PRESCALER				1
#define TIMER_PRESCALER_8				2
#define TIMER_PRESCALER_64				3
#define TIMER_PRESCALER_256				4
#define TIMER_PRESCALER_1024			5

/*============================================================================*/
/* Common options for ENABLED/DISABLED                                         */
/*----------------------------------------------------------------------------*/
#ifndef ENABLED
#define ENABLED		1
#endif
#ifndef DISABLED
#define DISABLED	0
#endif

#endif /* DCMOTOR_CONFIG_H_ */
