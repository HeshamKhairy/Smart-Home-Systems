/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  Application       ********************/
/**************   SWC:    HMI_interface     ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#ifndef HMI_INTERFACE_H_
#define HMI_INTERFACE_H_

void HMI_voidSendString(const char* Copy_pcString);

void HMI_voidSendLine(const char* Copy_pcString);

u8 HMI_u8ReceiveChar(void);

u8 HMI_u8ReceiveString(u8* Copy_pu8Buffer, u8 Copy_u8MaxLength);

#endif /* HMI_INTERFACE_H_ */
