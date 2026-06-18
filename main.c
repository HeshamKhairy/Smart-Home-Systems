/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  Application       ********************/
/**************   SWC:    main              ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"

#include "DIO_interface.h"
#include "UART_interface.h"
#include "ADC_interface.h"
#include "GIE_interface.h"

#include "Servo_interface.h"
#include "DCMotor_interface.h"
#include "Buzzer_interface.h"

#include "App_config.h"
#include "HMI_interface.h"
#include "Auth_interface.h"
#include "Menu_interface.h"
#include "Light_interface.h"
#include "Fan_interface.h"

/*Local helper: initialize all MCAL and HAL modules required by the project*/
static void App_voidSystemInit(void)
{
	/*Initialize port directions and default pin states*/
	PORT_voidInit();

	/*Initialize UART for Bluetooth / Virtual Terminal communication*/
	UART_voidInit();

	/*Initialize ADC for LDR and LM35 sensors*/
	ADC_voidInit();

	/*Initialize actuators: servo, fan motor, buzzer, and LED*/
	Servo_voidInit();
	DCMotor_voidInit();
	Buzzer_voidInit();
	Light_voidInit();
	Fan_voidInit();
}

/*Local helper: run authentication loop until login succeeds*/
static void App_voidRunAuthentication(void)
{
	u8 Local_u8LoginStatus = NOK;

	/*Repeat login sequence until valid credentials are entered*/
	while(Local_u8LoginStatus != OK)
	{
		Local_u8LoginStatus = Auth_u8Login();
	}
}

/*Local helper: receive a valid menu option, skipping newline characters*/
static u8 App_u8ReceiveMenuChoice(void)
{
	u8 Local_u8Choice = 0;
	u8 Local_u8ValidChoice = 0;

	while(Local_u8ValidChoice == 0)
	{
		Local_u8Choice = HMI_u8ReceiveChar();

		if((Local_u8Choice != '\r') && (Local_u8Choice != '\n'))
		{
			Local_u8ValidChoice = 1;
		}
	}

	/*Move response messages to the next line below the selected option*/
	HMI_voidSendLine("");

	return Local_u8Choice;
}

/*Local helper: run main smart home control loop after successful login*/
static void App_voidRunMainLoop(void)
{
	u8 Local_u8UserChoice = 0;

	/*Display welcome message and main menu*/
	Menu_voidDisplayWelcome();
	Menu_voidDisplayOptions();

	/*Continuously wait for user commands via UART*/
	while(1)
	{
		/*Read menu option character from user (skip Enter key characters)*/
		Local_u8UserChoice = App_u8ReceiveMenuChoice();

		/*Execute selected option and redisplay menu*/
		Menu_voidHandleOption(Local_u8UserChoice);
		Menu_voidDisplayOptions();
	}
}

int main(void)
{
	/*Initialize all hardware modules*/
	App_voidSystemInit();

	/*Enable global interrupts (required if any async driver is used later)*/
	GIE_voidEnable();

	/*Run login sequence: Welcome -> ID -> Password -> Check*/
	App_voidRunAuthentication();

	/*Run smart home menu and control loop*/
	App_voidRunMainLoop();

	return 0;
}
