/*************************************************************/
/*************************************************************/
/**************   Author: Hisham Khairy   ********************/
/**************   Layer:  HAL   		  ********************/
/**************   SWC:    Servo_interface   ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/

#ifndef SERVO_INTERFACE_H_
#define SERVO_INTERFACE_H_

void Servo_voidInit(void);

void Servo_voidSetAngle(u8 Copy_u8Angle);

void Servo_voidSetPulseWidth(u16 Copy_u16PulseWidthUs);

#endif /* SERVO_INTERFACE_H_ */
