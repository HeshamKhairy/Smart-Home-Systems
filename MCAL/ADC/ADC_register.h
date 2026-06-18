/*************************************************************/
/*************************************************************/
/**************   Author:Hisham Khairy    ********************/
/**************   Layer: MCAL   		  ********************/
/**************   SWC:   ADC_Register     ********************/
/**************   Version:1.00   		  ********************/
/*************************************************************/
/*************************************************************/

#ifndef   ADC_Register_H_
#define   ADC_Register_H_

/* ADC multiplexer selection register */
#define ADMUX					*((volatile u8*)0x27)
#define ADMUX_REFS1				7	/* Reference selection bit 1 */
#define ADMUX_REFS0				6	/* Reference selection bit 0 */
#define ADMUX_ADLAR				5	/* Left adjust result bit */

/* ADC control and status register A */
#define ADCSRA					*((volatile u8*)0x26)
#define ADCSRA_ADEN				7	/* ADC enable */
#define ADCSRA_ADSC				6	/* Start conversion */
#define ADCSRA_ADATE			5	/* Auto trigger enable */
#define ADCSRA_ADIF				4	/* Conversion complete flag */
#define ADCSRA_ADIE				3	/* Conversion complete interrupt enable */
#define ADCSRA_ADPS2			2	/* Prescaler bit 2 */
#define ADCSRA_ADPS1			1	/* Prescaler bit 1 */
#define ADCSRA_ADPS0			0	/* Prescaler bit 0 */

/* ADC data registers */
#define ADCH			*((volatile u8*)0x25)	/* ADC data high byte */
#define ADCL			*((volatile u8*)0x24)	/* ADC data low byte */

#endif
