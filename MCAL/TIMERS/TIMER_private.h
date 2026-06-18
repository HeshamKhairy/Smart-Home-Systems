/*************************************************************/
/*************************************************************/
/**************   Author: Hisham          ********************/
/**************   Layer:  MCAL   		  ********************/
/**************   SWC:    TIMER_Private   ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#ifndef TIMER_PRIVATE_H_
#define TIMER_PRIVATE_H_

/*Timer0 waveform generation modes*/
#define TIMER0_NORMAL_MODE				0
#define TIMER0_PHASE_CORRECT_PWM_MODE	1
#define TIMER0_CTC_MODE					2
#define TIMER0_FAST_PWM_MODE			3

/*Timer0 compare output mode for non-PWM modes*/
#define TIMER0_OC0_DISCONNECTED			0
#define TIMER0_OC0_TOGGLE_ON_MATCH		1
#define TIMER0_OC0_CLEAR_ON_MATCH		2
#define TIMER0_OC0_SET_ON_MATCH			3

/*Timer0 compare output mode for PWM modes*/
#define TIMER0_OC0_NON_INVERTING		2
#define TIMER0_OC0_INVERTING			3

/*Timer clock select*/
#define TIMER_NO_CLOCK_SOURCE			0
#define TIMER_NO_PRESCALER				1
#define TIMER_PRESCALER_8				2
#define TIMER_PRESCALER_64				3
#define TIMER_PRESCALER_256				4
#define TIMER_PRESCALER_1024			5
#define TIMER_EXT_FALLING_EDGE			6
#define TIMER_EXT_RISING_EDGE			7

#endif
