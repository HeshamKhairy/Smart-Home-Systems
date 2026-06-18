/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  Application       ********************/
/**************   SWC:    App_config        ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#ifndef APP_CONFIG_H_
#define APP_CONFIG_H_

/*============================================================================*/
/* System clock frequency (must match Eclipse + Proteus crystal)            */
/*----------------------------------------------------------------------------*/
#define APP_F_CPU						8000000UL

/*============================================================================*/
/* User authentication credentials                                            */
/*----------------------------------------------------------------------------*/
#define APP_USER_ID						"1234"
#define APP_USER_PASSWORD				"0000"

/*Maximum length for received ID and password strings*/
#define APP_ID_MAX_LENGTH				8
#define APP_PASSWORD_MAX_LENGTH			8

/*============================================================================*/
/* LED configuration                                                          */
/*----------------------------------------------------------------------------*/
#define APP_LED_PORT					DIO_u8PORTA
#define APP_LED_PIN						DIO_u8PIN1

/*Software PWM used during LDR brightness adjustment (microseconds per cycle)*/
#define APP_LED_PWM_PERIOD_US			1000
#define APP_LED_PWM_DEMO_TIME_MS		1500

/*Level at or above this value keeps the LED ON after adjustment (0 - 255)*/
#define APP_LED_ON_THRESHOLD			127

/*Number of consecutive LDR samples averaged to reduce noise*/
#define APP_LDR_SAMPLE_COUNT			3

/*============================================================================*/
/* ADC sensor channels (MUX channel number, NOT physical pin number)        */
/*----------------------------------------------------------------------------*/
/* ATmega32 PDIP pin map for this project:                                    */
/*  Pin 40 = PA0 = ADC0 -> LDR                                                */
/*  Pin 39 = PA1          -> LED                                              */
/*  Pin 38 = PA2 = ADC2 -> LM35                                               */
/*----------------------------------------------------------------------------*/
#define APP_LDR_ADC_CHANNEL				0
#define APP_LM35_ADC_CHANNEL			2

/*============================================================================*/
/* Door (Servo) angle configuration                                         */
/*----------------------------------------------------------------------------*/
#define APP_DOOR_OPEN_ANGLE				180
#define APP_DOOR_CLOSE_ANGLE			0

/*============================================================================*/
/* Fan speed mapping based on LM35 temperature (degrees Celsius)            */
/*----------------------------------------------------------------------------*/
#define APP_FAN_TEMP_MIN_C				20
#define APP_FAN_TEMP_MAX_C				45
#define APP_FAN_SPEED_MIN				50
#define APP_FAN_SPEED_MAX				255

/*============================================================================*/
/* Menu option identifiers (sent via UART as ASCII digit)                     */
/*----------------------------------------------------------------------------*/
#define APP_MENU_OPEN_DOOR				'1'
#define APP_MENU_CLOSE_DOOR				'2'
#define APP_MENU_OPEN_LIGHT				'3'
#define APP_MENU_CLOSE_LIGHT			'4'
#define APP_MENU_ADJUST_BRIGHTNESS		'5'
#define APP_MENU_OPEN_FAN				'6'
#define APP_MENU_CLOSE_FAN				'7'
#define APP_MENU_ADJUST_FAN_SPEED		'8'
#define APP_MENU_PLAY_MUSIC				'9'

#endif /* APP_CONFIG_H_ */
