/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  Application       ********************/
/**************   SWC:    Menu_program      ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"

#include "App_config.h"
#include "HMI_interface.h"
#include "Door_interface.h"
#include "Light_interface.h"
#include "Fan_interface.h"
#include "Music_interface.h"

#include "Menu_interface.h"

void Menu_voidDisplayWelcome(void)
{
	/*Display welcome message after successful login*/
	HMI_voidSendLine("Welcome to my smart home");
}

void Menu_voidDisplayOptions(void)
{
	/*Display main control menu options*/
	HMI_voidSendLine("========== Smart Home Menu ==========");
	HMI_voidSendLine("1 - Open the door");
	HMI_voidSendLine("2 - Close the door");
	HMI_voidSendLine("3 - Open lighting");
	HMI_voidSendLine("4 - Close lighting");
	HMI_voidSendLine("5 - Adjust brightness");
	HMI_voidSendLine("6 - Open fan");
	HMI_voidSendLine("7 - Close fan");
	HMI_voidSendLine("8 - Adjust fan speed");
	HMI_voidSendLine("9 - Play music");
	HMI_voidSendLine("=====================================");
	HMI_voidSendLine("Enter your choice:");
}

void Menu_voidHandleOption(u8 Copy_u8Option)
{
	/*Execute the selected menu action*/
	if(Copy_u8Option == APP_MENU_OPEN_DOOR)
	{
		Door_voidOpen();
	}
	else if(Copy_u8Option == APP_MENU_CLOSE_DOOR)
	{
		Door_voidClose();
	}
	else if(Copy_u8Option == APP_MENU_OPEN_LIGHT)
	{
		Light_voidOn();
	}
	else if(Copy_u8Option == APP_MENU_CLOSE_LIGHT)
	{
		Light_voidOff();
	}
	else if(Copy_u8Option == APP_MENU_ADJUST_BRIGHTNESS)
	{
		Light_voidAdjustBrightness();
	}
	else if(Copy_u8Option == APP_MENU_OPEN_FAN)
	{
		Fan_voidOn();
	}
	else if(Copy_u8Option == APP_MENU_CLOSE_FAN)
	{
		Fan_voidOff();
	}
	else if(Copy_u8Option == APP_MENU_ADJUST_FAN_SPEED)
	{
		Fan_voidAdjustSpeed();
	}
	else if(Copy_u8Option == APP_MENU_PLAY_MUSIC)
	{
		Music_voidPlay();
	}
	else
	{
		HMI_voidSendLine("Invalid choice! Please enter 1-9");
	}
}
