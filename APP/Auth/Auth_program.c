/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  Application       ********************/
/**************   SWC:    Auth_program      ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"

#include "App_config.h"
#include "HMI_interface.h"

#include "Auth_interface.h"

/*Local helper: compare two null-terminated strings, returns OK if equal*/
static u8 Auth_u8CompareStrings(const char* Copy_pcString1, const char* Copy_pcString2)
{
	u8 Local_u8Index = 0;
	u8 Local_u8Result = NOK;
	u8 Local_u8Mismatch = 0;

	while((Local_u8Mismatch == 0) &&
	      (Copy_pcString1[Local_u8Index] != '\0') &&
	      (Copy_pcString2[Local_u8Index] != '\0'))
	{
		if(Copy_pcString1[Local_u8Index] != Copy_pcString2[Local_u8Index])
		{
			Local_u8Mismatch = 1;
		}
		else
		{
			Local_u8Index++;
		}
	}

	if((Local_u8Mismatch == 0) &&
	   (Copy_pcString1[Local_u8Index] == '\0') &&
	   (Copy_pcString2[Local_u8Index] == '\0'))
	{
		Local_u8Result = OK;
	}

	return Local_u8Result;
}

u8 Auth_u8Login(void)
{
	u8 Local_u8AuthResult = NOK;
	u8 Local_au8UserId[APP_ID_MAX_LENGTH];
	u8 Local_au8UserPassword[APP_PASSWORD_MAX_LENGTH];

	/*Step 1: Welcome message*/
	HMI_voidSendLine("Welcome");

	/*Step 2: Request user ID*/
	HMI_voidSendLine("Enter ID:");
	HMI_u8ReceiveString(Local_au8UserId, APP_ID_MAX_LENGTH);

	/*Step 3: Request password*/
	HMI_voidSendLine("Enter Password:");
	HMI_u8ReceiveString(Local_au8UserPassword, APP_PASSWORD_MAX_LENGTH);

	/*Step 4: Validate credentials*/
	if((Auth_u8CompareStrings((const char*)Local_au8UserId, APP_USER_ID) == OK) &&
	   (Auth_u8CompareStrings((const char*)Local_au8UserPassword, APP_USER_PASSWORD) == OK))
	{
		Local_u8AuthResult = OK;
		HMI_voidSendLine("Login successful");
	}
	else
	{
		Local_u8AuthResult = NOK;
		HMI_voidSendLine("Wrong ID or Password");
	}

	return Local_u8AuthResult;
}
