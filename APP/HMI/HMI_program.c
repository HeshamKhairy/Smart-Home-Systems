/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  Application       ********************/
/**************   SWC:    HMI_program       ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"

#include "UART_interface.h"

#include "HMI_interface.h"

/*Local helper: echo received character back to Virtual Terminal / Bluetooth app*/
static void HMI_voidEchoChar(u8 Copy_u8Character)
{
	if(Copy_u8Character == '\r')
	{
		/*Echo Enter key as new line on terminal display*/
		UART_u8TransmitSynch('\r');
		UART_u8TransmitSynch('\n');
	}
	else if(Copy_u8Character == '\n')
	{
		/*Echo line feed only if carriage return was not sent already*/
		UART_u8TransmitSynch('\r');
		UART_u8TransmitSynch('\n');
	}
	else
	{
		/*Echo typed character so user can see input on terminal*/
		UART_u8TransmitSynch(Copy_u8Character);
	}
}

void HMI_voidSendString(const char* Copy_pcString)
{
	/*Transmit a null-terminated string over UART (Bluetooth / Virtual Terminal)*/
	UART_u8TransmitStringSynch((u8*)Copy_pcString);
}

void HMI_voidSendLine(const char* Copy_pcString)
{
	/*Send string followed by carriage return and line feed*/
	HMI_voidSendString(Copy_pcString);
	HMI_voidSendString("\r\n");
}

u8 HMI_u8ReceiveChar(void)
{
	u8 Local_u8ReceivedChar = 0;
	u8 Local_u8ReceiveStatus = NOK;

	/*Block until one valid character is successfully received from UART*/
	while(Local_u8ReceiveStatus != OK)
	{
		Local_u8ReceiveStatus = UART_u8ReceiveSynch(&Local_u8ReceivedChar);
	}

	/*Echo received character back to terminal display*/
	HMI_voidEchoChar(Local_u8ReceivedChar);

	return Local_u8ReceivedChar;
}

u8 HMI_u8ReceiveString(u8* Copy_pu8Buffer, u8 Copy_u8MaxLength)
{
	u8 Local_u8Index = 0;
	u8 Local_u8ReceivedChar = 0;
	u8 Local_u8ReceiveDone = 0;
	u8 Local_u8ReceivedLength = 0;

	/*Clear destination buffer*/
	while(Local_u8Index < Copy_u8MaxLength)
	{
		Copy_pu8Buffer[Local_u8Index] = 0;
		Local_u8Index++;
	}

	Local_u8Index = 0;

	/*Clear stale/noise bytes before waiting for user input*/
	UART_voidFlushRx();

	/*Receive characters until newline or buffer is full*/
	while((Local_u8Index < (Copy_u8MaxLength - 1)) && (Local_u8ReceiveDone == 0))
	{
		Local_u8ReceivedChar = HMI_u8ReceiveChar();

		if((Local_u8ReceivedChar == '\r') || (Local_u8ReceivedChar == '\n'))
		{
			if(Local_u8Index > 0)
			{
				Local_u8ReceiveDone = 1;
			}
		}
		else if(Local_u8ReceivedChar != '\0')
		{
			Copy_pu8Buffer[Local_u8Index] = Local_u8ReceivedChar;
			Local_u8Index++;
		}
		else
		{
			/*Ignore null characters caused by UART receive errors*/
		}
	}

	/*Null-terminate received string*/
	Copy_pu8Buffer[Local_u8Index] = '\0';
	Local_u8ReceivedLength = Local_u8Index;

	return Local_u8ReceivedLength;
}
