#include "delay.h"
#include "sys.h"
#include "led.h"
#include "lcd_init.h"
#include "lcd.h"
#include "pic.h"
#include "bsp_adc.h"


int main(void)
{
	
	
	delay_init();
	LCD_Init();//LCD初始化
	LCD_Fill(0,0,LCD_W,LCD_H,WHITE);	
//	LCD_ShowPicture(20,45,120,29,gImage_pic1);
//	LCD_ShowString(10,0,"Hello!",BLACK,WHITE,16,0);
//	LCD_ShowChinese(50,20,"亚博智能",BLACK,WHITE,16,0);	
	
	ele_Init();
	LCD_Fill(0,0,LCD_W,LCD_H,BLACK); //清屏
	while(1)
	{
		EleDataDeal();
	}
}


