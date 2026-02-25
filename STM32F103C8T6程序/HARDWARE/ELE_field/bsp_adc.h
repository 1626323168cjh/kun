#ifndef __BSP_ADC_H
#define __BSP_ADC_H	

#include <stdio.h>
#include <string.h> 
#include "stm32f10x.h"
#include "stm32f10x_adc.h"
#include "lcd_init.h"
#include "lcd.h"

u16 Get_Adc(u8 ch);
void  ele_Init(void);
void EleDataDeal(void);
void getEleData(void);
int guiyi_way(void);

#endif 












