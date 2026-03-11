#ifndef __AD_H
#define __AD_H

void ADC1_Init(void);
uint16_t ADC_ReadChannel(uint8_t channel);
uint16_t Read_PA0(void);
uint16_t Read_PB1(void);
#endif
