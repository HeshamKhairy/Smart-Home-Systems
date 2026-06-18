/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  Application       ********************/
/**************   SWC:    Door_program      ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"

#include "App_config.h"
#include "Servo_interface.h"
#include "HMI_interface.h"

#include "Door_interface.h"

void Door_voidOpen(void)
{
	/*Rotate servo to open position (180 degrees)*/
	Servo_voidSetAngle(APP_DOOR_OPEN_ANGLE);
	HMI_voidSendLine("Door opened");
}

void Door_voidClose(void)
{
	/*Rotate servo to close position (0 degrees)*/
	Servo_voidSetAngle(APP_DOOR_CLOSE_ANGLE);
	HMI_voidSendLine("Door closed");
}
