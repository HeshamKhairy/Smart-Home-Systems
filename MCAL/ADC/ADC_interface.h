/*************************************************************/
/*************************************************************/
/**************   Author:Hisham Khairy    ********************/
/**************   Layer: MCAL   		  ********************/
/**************   SWC:   ADC_interface    ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/
/*************************************************************/

#ifndef ADC_interface_H_
#define ADC_interface_H_

typedef struct
{
	u8* ChannelArr;
	u8  ChainSize;
	u8* ResultArr;
	void (*NotificationFunc)(void);

}ADC_Chain_t;

void ADC_voidInit(void);

u8 ADC_u8StartConversionSynch(u8 Copy_u8Channel, u8* Copy_pu8Reading);

u8 ADC_u8StartConversionAsynch(u8 Copy_u8Channel, u8* Copy_pu8Reading, void(*Copy_pvNotificationFunc)(void));

u8 ADC_u8StartChainConversionAsynch(ADC_Chain_t* Copy_pChain);


#endif
