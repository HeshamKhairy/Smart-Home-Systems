/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  HAL   		  ********************/
/**************   SWC:    Buzzer_interface ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#ifndef BUZZER_INTERFACE_H_
#define BUZZER_INTERFACE_H_

void Buzzer_voidInit(void);

void Buzzer_voidOn(void);

void Buzzer_voidOff(void);

void Buzzer_voidPlayTone(u16 Copy_u16FrequencyHz, u16 Copy_u16DurationMs);

#endif /* BUZZER_INTERFACE_H_ */
