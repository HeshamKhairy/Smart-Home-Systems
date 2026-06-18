/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  HAL   		  ********************/
/**************   SWC:    Servo_config    ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#ifndef SERVO_CONFIG_H_
#define SERVO_CONFIG_H_

/*============================================================================*/
/* System clock frequency (used for timer calculations)                       */
/*----------------------------------------------------------------------------*/
#define SERVO_F_CPU						8000000UL

/*============================================================================*/
/* Servo signal timing configuration (standard hobby servo: 50 Hz)            */
/*----------------------------------------------------------------------------*/
/*PWM frame period in microseconds (20 ms = 50 Hz)*/
#define SERVO_PWM_PERIOD_US				20000

/*Minimum and maximum pulse width in microseconds (standard SG90: 1ms-2ms = 0-180 deg)*/
#define SERVO_MIN_PULSE_US				1000
#define SERVO_MAX_PULSE_US				2000

/*Servo angle range in degrees*/
#define SERVO_MIN_ANGLE					0
#define SERVO_MAX_ANGLE					180

/*Initial servo angle after initialization (0 = door closed)*/
#define SERVO_INIT_ANGLE				0

/*============================================================================*/
/* Timer1 prescaler configuration for servo PWM                               */
/*----------------------------------------------------------------------------*/
/*Prescaler 8 -> Timer clock = F_CPU / 8 = 1 MHz (1 us per tick at 8 MHz)*/
#define SERVO_TIMER_PRESCALER			SERVO_PRESCALER_8

#define SERVO_PRESCALER_8				0
#define SERVO_PRESCALER_64				1

/*============================================================================*/
/* Hardware note                                                              */
/*----------------------------------------------------------------------------*/
/*This driver uses Timer1 Channel A (OC1A) which is fixed on pin PD5 in ATmega32*/
/*ATmega32 PDIP: Pin 19 = PD5 = OC1A*/
/*Make sure OC1A pin is configured as output in the application/port init      */
/*----------------------------------------------------------------------------*/
#define SERVO_OC1A_PORT					DIO_u8PORTD
#define SERVO_OC1A_PIN					DIO_u8PIN5

#endif /* SERVO_CONFIG_H_ */
