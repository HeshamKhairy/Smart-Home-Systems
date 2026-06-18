/*************************************************************/
/*************************************************************/
/**************   Author: Hisham          ********************/
/**************   Layer:  MCAL   		  ********************/
/**************   SWC:    TIMER_Interface ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#ifndef TIMER_INTERFACE_H_
#define TIMER_INTERFACE_H_

#define ICU_RISING_EDGE		 1
#define ICU_FALLING_EDGE	 0

void TIMER0_voidInit(void);

u8 Timer0_u8OverflowSetCallBack(void(*Copy_pvCallBackFunc)(void));

u8 Timer0_u8CompMatchSetCallBack(void(*Copy_pvCallBackFunc)(void));

void Timer0_voidSetPreload(u8 Copy_u8Preload);

void Timer1_voidInit(void);

void Timer1_voidSetChannelACompValue(u16 Copy_u16Value);

void Timer1_voidSetPreloadValue(u16 Copy_u16Value);

u16 Timer1_u16ReadTimerValue(void);

void ICU_voidInit(void);

u8 ICU_u8SetCallBack(void (*Copy_pvCallBackFunc)(void));

u8 ICU_u8SetTriggerEdge(u8 Copy_u8Edge);

void ICU_voidEnableInterrupt(void);

u16 ICU_u16ReadInputCapture(void);

void ICU_voidDisableInterrupt(void);


u8 TIMER0_u8SetCallBack(void (*Copy_pvCallBackFunc)(void));

void TIMER0_voidSetCompMatchValue(u8 Copy_u8Value);

void Timer1_voidSetTimerValue(u16 Copy_u16Value);







#endif
