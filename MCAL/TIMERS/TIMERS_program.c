/*************************************************************/
/*************************************************************/
/**************   Author: Hisham          ********************/
/**************   Layer:  MCAL   		  ********************/
/**************   SWC:    TIMER_Program   ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "TIMER_interface.h"
#include "TIMER_register.h"
#include "TIMER_private.h"
#include "TIMER_config.h"

/* Function pointer for TIMER0 callback (set by TIMER0_u8SetCallBack) */
static void (*Timer0_pvOverFlowCallBackFunc)(void) = NULL;

static void (*Timer0_pvCompMatchCallBackFunc)(void) = NULL;

static void (*TIMER0_pvCallBackFunc)(void) = NULL;

static void (*ICU_pvCallBackFunc)(void) = NULL;

void TIMER0_voidInit(void)
{
	/*Select Timer0 waveform generation mode*/
#if TIMER0_WAVEFORM_MODE == TIMER0_NORMAL_MODE
	CLR_BIT(TCCR0,TCCR0_WGM00);
	CLR_BIT(TCCR0,TCCR0_WGM01);
#elif TIMER0_WAVEFORM_MODE == TIMER0_PHASE_CORRECT_PWM_MODE
	SET_BIT(TCCR0,TCCR0_WGM00);
	CLR_BIT(TCCR0,TCCR0_WGM01);
#elif TIMER0_WAVEFORM_MODE == TIMER0_CTC_MODE
	CLR_BIT(TCCR0,TCCR0_WGM00);
	SET_BIT(TCCR0,TCCR0_WGM01);
#elif TIMER0_WAVEFORM_MODE == TIMER0_FAST_PWM_MODE
	SET_BIT(TCCR0,TCCR0_WGM00);
	SET_BIT(TCCR0,TCCR0_WGM01);
#else
#error "Wrong TIMER0_WAVEFORM_MODE configuration option"
#endif

	/*Set compare output mode*/
#if TIMER0_COMPARE_OUTPUT_MODE == TIMER0_OC0_DISCONNECTED
	CLR_BIT(TCCR0,TCCR0_COM00);
	CLR_BIT(TCCR0,TCCR0_COM01);
#elif TIMER0_COMPARE_OUTPUT_MODE == TIMER0_OC0_TOGGLE_ON_MATCH
	SET_BIT(TCCR0,TCCR0_COM00);
	CLR_BIT(TCCR0,TCCR0_COM01);
#elif TIMER0_COMPARE_OUTPUT_MODE == TIMER0_OC0_CLEAR_ON_MATCH
	CLR_BIT(TCCR0,TCCR0_COM00);
	SET_BIT(TCCR0,TCCR0_COM01);
#elif TIMER0_COMPARE_OUTPUT_MODE == TIMER0_OC0_SET_ON_MATCH
	SET_BIT(TCCR0,TCCR0_COM00);
	SET_BIT(TCCR0,TCCR0_COM01);
#else
#error "Wrong TIMER0_COMPARE_OUTPUT_MODE configuration option"
#endif

	/*Set initial timer and compare values*/
	TCNT0 = TIMER0_INITIAL_VALUE;
	OCR0 = TIMER0_COMPARE_MATCH_VALUE;

	/*Enable/Disable Timer0 overflow interrupt*/
#if TIMER0_OVF_INTERRUPT_ENABLE == 1
	SET_BIT(TIMSK,TIMSK_TOIE0);
#elif TIMER0_OVF_INTERRUPT_ENABLE == 0
	CLR_BIT(TIMSK,TIMSK_TOIE0);
#else
#error "Wrong TIMER0_OVF_INTERRUPT_ENABLE configuration option"
#endif

	/*Enable/Disable Timer0 compare match interrupt*/
#if TIMER0_CTC_INTERRUPT_ENABLE == 1
	SET_BIT(TIMSK,TIMSK_OCIE0);
#elif TIMER0_CTC_INTERRUPT_ENABLE == 0
	CLR_BIT(TIMSK,TIMSK_OCIE0);
#else
#error "Wrong TIMER0_CTC_INTERRUPT_ENABLE configuration option"
#endif

	/*Select Timer0 clock source/prescaler*/
#if TIMER0_CLOCK_SELECT == TIMER_NO_CLOCK_SOURCE
	CLR_BIT(TCCR0,TCCR0_CS00);
	CLR_BIT(TCCR0,TCCR0_CS01);
	CLR_BIT(TCCR0,TCCR0_CS02);
#elif TIMER0_CLOCK_SELECT == TIMER_NO_PRESCALER
	SET_BIT(TCCR0,TCCR0_CS00);
	CLR_BIT(TCCR0,TCCR0_CS01);
	CLR_BIT(TCCR0,TCCR0_CS02);
#elif TIMER0_CLOCK_SELECT == TIMER_PRESCALER_8
	CLR_BIT(TCCR0,TCCR0_CS00);
	SET_BIT(TCCR0,TCCR0_CS01);
	CLR_BIT(TCCR0,TCCR0_CS02);
#elif TIMER0_CLOCK_SELECT == TIMER_PRESCALER_64
	SET_BIT(TCCR0,TCCR0_CS00);
	SET_BIT(TCCR0,TCCR0_CS01);
	CLR_BIT(TCCR0,TCCR0_CS02);
#elif TIMER0_CLOCK_SELECT == TIMER_PRESCALER_256
	CLR_BIT(TCCR0,TCCR0_CS00);
	CLR_BIT(TCCR0,TCCR0_CS01);
	SET_BIT(TCCR0,TCCR0_CS02);
#elif TIMER0_CLOCK_SELECT == TIMER_PRESCALER_1024
	SET_BIT(TCCR0,TCCR0_CS00);
	CLR_BIT(TCCR0,TCCR0_CS01);
	SET_BIT(TCCR0,TCCR0_CS02);
#elif TIMER0_CLOCK_SELECT == TIMER_EXT_FALLING_EDGE
	CLR_BIT(TCCR0,TCCR0_CS00);
	SET_BIT(TCCR0,TCCR0_CS01);
	SET_BIT(TCCR0,TCCR0_CS02);
#elif TIMER0_CLOCK_SELECT == TIMER_EXT_RISING_EDGE
	SET_BIT(TCCR0,TCCR0_CS00);
	SET_BIT(TCCR0,TCCR0_CS01);
	SET_BIT(TCCR0,TCCR0_CS02);
#else
#error "Wrong TIMER0_CLOCK_SELECT configuration option"
#endif
}

u8 Timer0_u8OverflowSetCallBack(void(*Copy_pvCallBackFunc)(void))
{
	u8 Local_u8ErrorState = OK;

	if(Copy_pvCallBackFunc!=NULL)
	{
		Timer0_pvOverFlowCallBackFunc = Copy_pvCallBackFunc;
	}
	else
	{
		Local_u8ErrorState = NULL_POINTER;
	}

	return Local_u8ErrorState;
}

u8 Timer0_u8CompMatchSetCallBack(void(*Copy_pvCallBackFunc)(void))
{
	u8 Local_u8ErrorState = OK;

	if(Copy_pvCallBackFunc!=NULL)
	{
		Timer0_pvCompMatchCallBackFunc = Copy_pvCallBackFunc;
	}
	else
	{
		Local_u8ErrorState = NULL_POINTER;
	}

	return Local_u8ErrorState;
}

void Timer0_voidSetPreload(u8 Copy_u8Preload)
{
	TCNT0 = Copy_u8Preload;
}

void Timer1_voidInit(void)
{
	/*Waveform generation mode: Normal mode*/
	CLR_BIT(TCCR1A,TCCR1A_WGM10);
	CLR_BIT(TCCR1A,TCCR1A_WGM11);
	CLR_BIT(TCCR1B,TCCR1B_WGM12);
	CLR_BIT(TCCR1B,TCCR1B_WGM13);

	/*Set initial values*/
	TCNT1 = TIMER1_INITIAL_VALUE;
	OCR1A = TIMER1_COMPARE_A_VALUE;

	/*Select Timer1 clock source/prescaler*/
#if TIMER1_CLOCK_SELECT == TIMER_NO_CLOCK_SOURCE
	CLR_BIT(TCCR1B,TCCR1B_CS10);
	CLR_BIT(TCCR1B,TCCR1B_CS11);
	CLR_BIT(TCCR1B,TCCR1B_CS12);
#elif TIMER1_CLOCK_SELECT == TIMER_NO_PRESCALER
	SET_BIT(TCCR1B,TCCR1B_CS10);
	CLR_BIT(TCCR1B,TCCR1B_CS11);
	CLR_BIT(TCCR1B,TCCR1B_CS12);
#elif TIMER1_CLOCK_SELECT == TIMER_PRESCALER_8
	CLR_BIT(TCCR1B,TCCR1B_CS10);
	SET_BIT(TCCR1B,TCCR1B_CS11);
	CLR_BIT(TCCR1B,TCCR1B_CS12);
#elif TIMER1_CLOCK_SELECT == TIMER_PRESCALER_64
	SET_BIT(TCCR1B,TCCR1B_CS10);
	SET_BIT(TCCR1B,TCCR1B_CS11);
	CLR_BIT(TCCR1B,TCCR1B_CS12);
#elif TIMER1_CLOCK_SELECT == TIMER_PRESCALER_256
	CLR_BIT(TCCR1B,TCCR1B_CS10);
	CLR_BIT(TCCR1B,TCCR1B_CS11);
	SET_BIT(TCCR1B,TCCR1B_CS12);
#elif TIMER1_CLOCK_SELECT == TIMER_PRESCALER_1024
	SET_BIT(TCCR1B,TCCR1B_CS10);
	CLR_BIT(TCCR1B,TCCR1B_CS11);
	SET_BIT(TCCR1B,TCCR1B_CS12);
#elif TIMER1_CLOCK_SELECT == TIMER_EXT_FALLING_EDGE
	CLR_BIT(TCCR1B,TCCR1B_CS10);
	SET_BIT(TCCR1B,TCCR1B_CS11);
	SET_BIT(TCCR1B,TCCR1B_CS12);
#elif TIMER1_CLOCK_SELECT == TIMER_EXT_RISING_EDGE
	SET_BIT(TCCR1B,TCCR1B_CS10);
	SET_BIT(TCCR1B,TCCR1B_CS11);
	SET_BIT(TCCR1B,TCCR1B_CS12);
#else
#error "Wrong TIMER1_CLOCK_SELECT configuration option"
#endif
}

void Timer1_voidSetChannelACompValue(u16 Copy_u16Value)
{
	OCR1A = Copy_u16Value;
}

void Timer1_voidSetPreloadValue(u16 Copy_u16Value)
{
	TCNT1 = Copy_u16Value;
}

u16 Timer1_u16ReadTimerValue(void)
{
	u16 Local_u16TimerValue = 0;

	Local_u16TimerValue = TCNT1;

	return Local_u16TimerValue;
}

void ICU_voidInit(void)
{
	/*Set trigger source*/
#if ICU_TRIGGER_EDGE == ICU_RISING_EDGE
	SET_BIT(TCCR1B,TCCR1B_ICES1);
#elif ICU_TRIGGER_EDGE == ICU_FALLING_EDGE
	CLR_BIT(TCCR1B,TCCR1B_ICES1);
#else
#error "Wrong ICU_TRIGGER_EDGE configuration option"
#endif

	/*Enable/Disable Input capture interrupt*/
#if ICU_INTERRUPT_ENABLE == 1
	SET_BIT(TIMSK,TIMSK_TICIE1);
#elif ICU_INTERRUPT_ENABLE == 0
	CLR_BIT(TIMSK,TIMSK_TICIE1);
#else
#error "Wrong ICU_INTERRUPT_ENABLE configuration option"
#endif
}

u8 ICU_u8SetCallBack(void (*Copy_pvCallBackFunc)(void))
{
	u8 Local_u8ErroState = OK;

	if(Copy_pvCallBackFunc != NULL)
	{
		ICU_pvCallBackFunc = Copy_pvCallBackFunc;
	}
	else
	{
		Local_u8ErroState = NULL_POINTER;
	}

	return Local_u8ErroState;
}

u8 ICU_u8SetTriggerEdge(u8 Copy_u8Edge)
{
	u8 Local_u8ErrorStatus = OK;

	if(Copy_u8Edge==ICU_RISING_EDGE)
	{
		SET_BIT(TCCR1B,TCCR1B_ICES1);
	}
	else if(Copy_u8Edge==ICU_FALLING_EDGE)
	{
		CLR_BIT(TCCR1B,TCCR1B_ICES1);
	}
	else
	{
		Local_u8ErrorStatus = NOK;
	}

	return Local_u8ErrorStatus;
}

void ICU_voidEnableInterrupt(void)
{
	SET_BIT(TIMSK,TIMSK_TICIE1);
}

u16 ICU_u16ReadInputCapture(void)
{
	u16 Local_u16CaptureValue = 0;

	Local_u16CaptureValue = ICR1;

	return Local_u16CaptureValue;
}

void ICU_voidDisableInterrupt(void)
{
	CLR_BIT(TIMSK,TIMSK_TICIE1);
}

u8 TIMER0_u8SetCallBack(void (*Copy_pvCallBackFunc)(void))
{
	u8 Local_u8ErrorState = OK;

	/*Set Timer0 overflow callback function*/
	TIMER0_pvCallBackFunc = Copy_pvCallBackFunc;
	Local_u8ErrorState = Timer0_u8OverflowSetCallBack(Copy_pvCallBackFunc);

	return Local_u8ErrorState;
}

void TIMER0_voidSetCompMatchValue(u8 Copy_u8Value)
{
	OCR0 = Copy_u8Value;
}

void Timer1_voidSetTimerValue(u16 Copy_u16Value)
{
	TCNT1= Copy_u16Value;
}

void __vector_10 (void) __attribute__((signal));
void __vector_10 (void)
{
	/*Timer0 Compare Match ISR*/
	if(Timer0_pvCompMatchCallBackFunc!=NULL)
	{
		Timer0_pvCompMatchCallBackFunc();
	}
}

void __vector_11 (void) __attribute__((signal));
void __vector_11 (void)
{
	/*Timer0 Overflow ISR*/
	if(Timer0_pvOverFlowCallBackFunc!=NULL)
	{
		Timer0_pvOverFlowCallBackFunc();
	}
	else if(TIMER0_pvCallBackFunc!=NULL)
	{
		TIMER0_pvCallBackFunc();
	}
}

/*ICU ISR*/
void __vector_6 (void) __attribute__((signal));
void __vector_6 (void)
{
	if(ICU_pvCallBackFunc!=NULL)
	{
		ICU_pvCallBackFunc();
	}
	else
	{
		/*Do nothing*/
	}
}
