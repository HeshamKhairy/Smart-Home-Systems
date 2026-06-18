/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  HAL   		  ********************/
/**************   SWC:    Servo_private   ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#ifndef SERVO_PRIVATE_H_
#define SERVO_PRIVATE_H_

/*Calculate Timer1 ticks per microsecond based on selected prescaler*/
#if SERVO_TIMER_PRESCALER == SERVO_PRESCALER_8
#define SERVO_TIMER_TICKS_PER_US		(SERVO_F_CPU / 8000000UL)
#elif SERVO_TIMER_PRESCALER == SERVO_PRESCALER_64
#define SERVO_TIMER_TICKS_PER_US		(SERVO_F_CPU / 64000000UL)
#else
#error "Wrong SERVO_TIMER_PRESCALER configuration option"
#endif

/*Timer1 TOP value for 20 ms PWM frame period*/
#define SERVO_PWM_TOP_VALUE				((SERVO_PWM_PERIOD_US * SERVO_TIMER_TICKS_PER_US) - 1)

#endif /* SERVO_PRIVATE_H_ */
