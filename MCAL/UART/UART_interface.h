/*************************************************************/
/*************************************************************/
/**************   Author:Hisham Khairy    ********************/
/**************   Layer: MCAL   		  ********************/
/**************   SWC:   UART_interface    ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/
/*************************************************************/

#ifndef UART_INTERFACE_H_
#define UART_INTERFACE_H_

void UART_voidInit(void);

void UART_voidFlushRx(void);

u8 UART_u8TransmitSynch(u8 Copy_u8Data);

u8 UART_u8ReceiveSynch(u8* Copy_pu8Data);

u8 UART_u8Transmit9BitSynch(u16 Copy_u16Data);

u8 UART_u8Receive9BitSynch(u16* Copy_pu16Data);

u8 UART_u8TransmitAsynch(u8 Copy_u8Data, void(*Copy_pvNotificationFunc)(void));

u8 UART_u8ReceiveAsynch(u8* Copy_pu8Data, void(*Copy_pvNotificationFunc)(void));

u8 UART_u8TransmitStringSynch(u8* Copy_pu8String);

u8 UART_u8SetBaudRate(u32 Copy_u32BaudRate);

u8 UART_u8SetRxCompleteCallBack(void(*Copy_pvCallBackFunc)(void));

u8 UART_u8SetTxCompleteCallBack(void(*Copy_pvCallBackFunc)(void));

u8 UART_u8SetDataRegEmptyCallBack(void(*Copy_pvCallBackFunc)(void));

u8 UART_u8EnableRxInterrupt(void);

u8 UART_u8DisableRxInterrupt(void);

u8 UART_u8EnableTxCompleteInterrupt(void);

u8 UART_u8DisableTxCompleteInterrupt(void);

u8 UART_u8EnableDataRegEmptyInterrupt(void);

u8 UART_u8DisableDataRegEmptyInterrupt(void);

#endif
