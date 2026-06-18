/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  MCAL   		  ********************/
/**************   SWC:    DIO_Config   	  ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#ifndef DIO_CONFIG_H_
#define DIO_CONFIG_H_

/*Choose : 0 for Input
		   1 for output		*/

/*PORTA: PA0=LDR(ADC0), PA1=LED, PA2=LM35(ADC2)*/
/*ATmega32 PDIP: Pin 40=PA0 | Pin 39=PA1 | Pin 38=PA2*/
#define PORTA_PIN0_DIR		 		0
#define PORTA_PIN1_DIR		 		1
#define PORTA_PIN2_DIR		 		0
#define PORTA_PIN3_DIR		 		0
#define PORTA_PIN4_DIR		 		0
#define PORTA_PIN5_DIR		 		0
#define PORTA_PIN6_DIR		 		0
#define PORTA_PIN7_DIR		 		0

/*PORTB: PB3=DC Motor PWM (OC0)*/
#define PORTB_PIN0_DIR		 		0
#define PORTB_PIN1_DIR		 		0
#define PORTB_PIN2_DIR		 		0
#define PORTB_PIN3_DIR		 		1
#define PORTB_PIN4_DIR		 		0
#define PORTB_PIN5_DIR		 		0
#define PORTB_PIN6_DIR		 		0
#define PORTB_PIN7_DIR		 		0

/*PORTC: not used in this project*/
#define PORTC_PIN0_DIR		 		0
#define PORTC_PIN1_DIR		 		0
#define PORTC_PIN2_DIR				0
#define PORTC_PIN3_DIR		 		0
#define PORTC_PIN4_DIR		 		0
#define PORTC_PIN5_DIR		 		0
#define PORTC_PIN6_DIR		 		0
#define PORTC_PIN7_DIR		 		0

/*PORTD: PD0=UART RX, PD1=UART TX, PD2=Buzzer, PD5=Servo (OC1A)*/
#define PORTD_PIN0_DIR		 		0
#define PORTD_PIN1_DIR		 		1
#define PORTD_PIN2_DIR		 		1
#define PORTD_PIN3_DIR		 		0
#define PORTD_PIN4_DIR		 		0
#define PORTD_PIN5_DIR		 		1
#define PORTD_PIN6_DIR		 		0
#define PORTD_PIN7_DIR		 		0

/*Choose: 0 for floating if input, low if output
		  1 for pulledup if input, high if output
*/

#define PORTA_PIN0_INITIAL_VALUE	0
#define PORTA_PIN1_INITIAL_VALUE	0
#define PORTA_PIN2_INITIAL_VALUE    0
#define PORTA_PIN3_INITIAL_VALUE    0
#define PORTA_PIN4_INITIAL_VALUE    0
#define PORTA_PIN5_INITIAL_VALUE    0
#define PORTA_PIN6_INITIAL_VALUE    0
#define PORTA_PIN7_INITIAL_VALUE    0

#define PORTB_PIN0_INITIAL_VALUE	0
#define PORTB_PIN1_INITIAL_VALUE	0
#define PORTB_PIN2_INITIAL_VALUE    0
#define PORTB_PIN3_INITIAL_VALUE    0
#define PORTB_PIN4_INITIAL_VALUE    0
#define PORTB_PIN5_INITIAL_VALUE    0
#define PORTB_PIN6_INITIAL_VALUE    0
#define PORTB_PIN7_INITIAL_VALUE    0

#define PORTC_PIN0_INITIAL_VALUE	0
#define PORTC_PIN1_INITIAL_VALUE	0
#define PORTC_PIN2_INITIAL_VALUE    0
#define PORTC_PIN3_INITIAL_VALUE    0
#define PORTC_PIN4_INITIAL_VALUE    0
#define PORTC_PIN5_INITIAL_VALUE    0
#define PORTC_PIN6_INITIAL_VALUE    0
#define PORTC_PIN7_INITIAL_VALUE    0

#define PORTD_PIN0_INITIAL_VALUE	0
#define PORTD_PIN1_INITIAL_VALUE	0
#define PORTD_PIN2_INITIAL_VALUE    0
#define PORTD_PIN3_INITIAL_VALUE    0
#define PORTD_PIN4_INITIAL_VALUE    0
#define PORTD_PIN5_INITIAL_VALUE    0
#define PORTD_PIN6_INITIAL_VALUE    0
#define PORTD_PIN7_INITIAL_VALUE    0

#endif
