/*************************************************************/
/*************************************************************/
/**************   Author:Hisham           ********************/
/**************   Layer: MCAL   		  ********************/
/**************   SWC:   ADC_Config       ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/
/*************************************************************/
/* ADC configuration for ATmega32                              */
/*************************************************************/

#ifndef ADC_CONFIG_H_
#define ADC_CONFIG_H_

/*----------------------------------------------------------------------------*/
/* Voltage reference selection                                                */
/* Options: AREF, AVCC, Reserved, Internal 2.56V                              */
/*----------------------------------------------------------------------------*/
#define ADC_VOLTAGE_REF    REFS_AVCC

#define REFS_AREF           0
#define REFS_AVCC           1
#define REFS_RESERVED       2
#define REFS_INTERNAL_2_56V 3

/*----------------------------------------------------------------------------*/
/* ADC result format                                                          */
/* RIGHT_ADJUST: 10-bit result, read ADCL then ADCH                           */
/* LEFT_ADJUST : 8-bit result in ADCH                                         */
/*----------------------------------------------------------------------------*/
#define ADC_RESULT_ADJUST   RIGHT_ADJUST

#define RIGHT_ADJUST        0
#define LEFT_ADJUST         1

/*----------------------------------------------------------------------------*/
/* ADC clock prescaler                                                        */
/* ADC clock should be between 50 kHz and 200 kHz for 10-bit mode             */
/* Options: DIV_2, DIV_4, DIV_8, DIV_16, DIV_32, DIV_64, DIV_128              */
/*----------------------------------------------------------------------------*/
#define ADC_PRESCALER       DIV_128

#define DIV_2               0
#define DIV_4               2
#define DIV_8               3
#define DIV_16              4
#define DIV_32              5
#define DIV_64              6
#define DIV_128             7

/*----------------------------------------------------------------------------*/
/* Auto trigger for ADC conversion                                            */
/* ENABLED : conversion starts from trigger source                            */
/* DISABLED: conversion starts manually                                       */
/*----------------------------------------------------------------------------*/
#define ADC_AUTO_TRIGGER    DISABLED

/*----------------------------------------------------------------------------*/
/* ADC interrupt initial state at startup                                     */
/*----------------------------------------------------------------------------*/
#define ADC_INTERRUPT_INITIAL_STATE   DISABLED

/*----------------------------------------------------------------------------*/
/* ADC module initial state at startup                                        */
/*----------------------------------------------------------------------------*/
#define ADC_INITIAL_STATE   ENABLED

/*----------------------------------------------------------------------------*/
/* Common enable and disable options                                          */
/*----------------------------------------------------------------------------*/
#ifndef ENABLED
#define ENABLED   1
#endif
#ifndef DISABLED
#define DISABLED  0
#endif

/*----------------------------------------------------------------------------*/
/* Timeout counter for synchronous ADC polling                                */
/*----------------------------------------------------------------------------*/
#define ADC_u32TIMEOUT      50000

#endif /* ADC_CONFIG_H_ */
