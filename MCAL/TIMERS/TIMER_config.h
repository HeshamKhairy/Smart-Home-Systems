/*************************************************************/
/*************************************************************/
/**************   Author: Hisham          ********************/
/**************   Layer:  MCAL   		  ********************/
/**************   SWC:    TIMER_Config    ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#ifndef TIMER_CONFIG_H_
#define TIMER_CONFIG_H_

/*Timer0 configuration options:
 * - TIMER0_NORMAL_MODE
 * - TIMER0_PHASE_CORRECT_PWM_MODE
 * - TIMER0_CTC_MODE
 * - TIMER0_FAST_PWM_MODE
 */
#define TIMER0_WAVEFORM_MODE		TIMER0_NORMAL_MODE

/*For non-PWM modes:
 * - TIMER0_OC0_DISCONNECTED
 * - TIMER0_OC0_TOGGLE_ON_MATCH
 * - TIMER0_OC0_CLEAR_ON_MATCH
 * - TIMER0_OC0_SET_ON_MATCH
 *
 * For PWM modes:
 * - TIMER0_OC0_NON_INVERTING
 * - TIMER0_OC0_INVERTING
 */
#define TIMER0_COMPARE_OUTPUT_MODE	TIMER0_OC0_DISCONNECTED

/*Timer0 clock select options:
 * - TIMER_NO_CLOCK_SOURCE
 * - TIMER_NO_PRESCALER
 * - TIMER_PRESCALER_8
 * - TIMER_PRESCALER_64
 * - TIMER_PRESCALER_256
 * - TIMER_PRESCALER_1024
 * - TIMER_EXT_FALLING_EDGE
 * - TIMER_EXT_RISING_EDGE
 */
#define TIMER0_CLOCK_SELECT			TIMER_PRESCALER_8

#define TIMER0_INITIAL_VALUE		0
#define TIMER0_COMPARE_MATCH_VALUE	0
#define TIMER0_OVF_INTERRUPT_ENABLE	1
#define TIMER0_CTC_INTERRUPT_ENABLE	0

/*Timer1 general configuration*/
#define TIMER1_CLOCK_SELECT			TIMER_PRESCALER_8
#define TIMER1_INITIAL_VALUE		0
#define TIMER1_COMPARE_A_VALUE		0

/*Input Capture Unit configuration*/
#define ICU_TRIGGER_EDGE			ICU_RISING_EDGE
#define ICU_INTERRUPT_ENABLE		1

#endif
