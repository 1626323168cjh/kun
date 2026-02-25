#include "bsp_adc.h"

int Sensor_Left_1,Sensor_Left_2,Sensor_Left_3;
int Sensor_Right_1,Sensor_Right_2,Sensor_Right_3;
int Sensor_Middle;
int ele_seat = 0;

/**************************************************************************
函数功能：电磁传感器采样初始化
入口参数：无
返回  值：无
作    者：
**************************************************************************/

//PA0-6  做电磁传感器采集
void  ele_Init(void)
{    
 	ADC_InitTypeDef ADC_InitStructure; 
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |RCC_APB2Periph_GPIOC |RCC_APB2Periph_ADC1	, ENABLE );	  //使能ADC1通道时钟
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);   //设置ADC分频因子6 72M/6=12,ADC最大时间不能超过14M
	//设置模拟通道输入引脚   
	
	//左边 ADC 0,1,2
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		//模拟输入引脚  悬空不为0，可以改为下拉
	GPIO_Init(GPIOA, &GPIO_InitStructure);	
	
	//中间 ADC 3
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		//模拟输入引脚  悬空不为0，可以改为下拉
	GPIO_Init(GPIOA, &GPIO_InitStructure);	
	
	//右边 ADC 4,5,6
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_4|GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		//模拟输入引脚  悬空不为0，可以改为下拉
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	ADC_DeInit(ADC1);  //复位ADC1,将外设 ADC1 的全部寄存器重设为缺省值
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	//ADC工作模式:ADC1和ADC2工作在独立模式
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;	//模数转换工作在单通道模式
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;	//模数转换工作在单次转换模式
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	//转换由软件而不是外部触发启动
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//ADC数据右对齐
	ADC_InitStructure.ADC_NbrOfChannel = 1;	//顺序进行规则转换的ADC通道的数目
	ADC_Init(ADC1, &ADC_InitStructure);	//根据ADC_InitStruct中指定的参数初始化外设ADCx的寄存器   
	ADC_Cmd(ADC1, ENABLE);	//使能指定的ADC1
	ADC_ResetCalibration(ADC1);	//使能复位校准  	 
	while(ADC_GetResetCalibrationStatus(ADC1));	//等待复位校准结束	
	ADC_StartCalibration(ADC1);	 //开启AD校准
	while(ADC_GetCalibrationStatus(ADC1));	 //等待校准结束
}		

/**************************************************************************
函数功能：AD采样
入口参数：ADC1 的通道
返回  值：AD转换结果
**************************************************************************/
u16 Get_Adc(u8 ch)   
{
	  	//设置指定ADC的规则组通道，一个序列，采样时间
	ADC_RegularChannelConfig(ADC1, ch, 1, ADC_SampleTime_239Cycles5 );	//ADC1,ADC通道,采样时间为239.5周期	  			     
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);		//使能指定的ADC1的软件转换启动功能		 
	while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));//等待转换结束
	return ADC_GetConversionValue(ADC1);	//返回最近一次ADC1规则组的转换结果
}

//得到的数据做归一算法
int guiyi_way(void)
{
	int sum , Sensor;
	int Sensor_Left,Sensor_Right;
	
	sum=(Sensor_Left_1*1+Sensor_Left_2*100+Sensor_Left_3*200) 
			+ Sensor_Middle *300 
			+(Sensor_Right_1*400+Sensor_Right_2*500+Sensor_Right_3*599);  //归一化处理
	
	Sensor_Left =  Sensor_Left_1+Sensor_Left_2+Sensor_Left_3;
	Sensor_Right = Sensor_Right_1+Sensor_Right_2+Sensor_Right_3;
	
	Sensor=sum/(Sensor_Left+Sensor_Middle+Sensor_Right);   //求偏差
	return Sensor;//返回目前的在磁场的位置
}

//获取传感器数据
void getEleData(void)
{
	//小车屁股对着自己，从左到右数
	Sensor_Left_1=Get_Adc(0);                //采集左边电感的数据
	Sensor_Left_2=Get_Adc(1);                //采集左边电感的数据
	Sensor_Left_3=Get_Adc(2);                //采集左边电感的数据
	
	Sensor_Middle=Get_Adc(3);              //采集中间电感的数据
	
	Sensor_Right_1=Get_Adc(4);               //采集右边电感的数据
	Sensor_Right_2=Get_Adc(5);               //采集右边电感的数据
	Sensor_Right_3=Get_Adc(6);               //采集右边电感的数据
	
}

//数据显示在LCD屏
void EleDataDeal(void)
{
	
	char ele_data[30]={'\0'};
	getEleData();
	ele_seat = guiyi_way();
	
	
	sprintf(ele_data,"ele_seat:%d   ",ele_seat);
	LCD_ShowString(0,0,(u8*)ele_data,BLACK,WHITE,16,0);
	
	sprintf(ele_data,"L1:%d  L2:%d ",Sensor_Left_1,Sensor_Left_2);
	LCD_ShowString(0,15,(u8*)ele_data,BLACK,WHITE,16,0);
	
	sprintf(ele_data,"L3:%d  R1:%d ",Sensor_Left_3,Sensor_Right_1);
	LCD_ShowString(0,30,(u8*)ele_data,BLACK,WHITE,16,0);
	
	sprintf(ele_data,"R2:%d  R3:%d   ",Sensor_Right_2,Sensor_Right_3);
	LCD_ShowString(0,45,(u8*)ele_data,BLACK,WHITE,16,0);
	
//	sprintf(ele_data,"MID:%d   ",Sensor_Middle);
//	LCD_ShowString(0,60,(u8*)ele_data,BLACK,WHITE,16,0);
	
	
}

