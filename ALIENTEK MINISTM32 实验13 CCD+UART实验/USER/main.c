#include "led.h"
#include "delay.h"
#include "sys.h"
#include "key.h"
#include "usart.h"
#include "wdg.h"
#include "timer.h"
#include "pwm.h"
#include "lcd.h"
#include "adc.h"
#include "stdio.h"

//ALIENTEK Mini STM32开发板范例代码13
//ADC 实验
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
 
#define CCD_CLK PAout(3)// PA3
#define CCD_SI  PAout(4)// PA4

void CCD_reader(u16 *p);
void CCD_init(void);
void CCD_display(u16 *p);
void CCD_send(u16 *p);

 int main(void)
 {
	u16 p[128];

	SystemInit();
	delay_init(72);	     //延时初始化
	NVIC_Configuration();
 	uart_init(115200);
 	LED_Init();
 	KEY_Init();
	LCD_Init();
	Adc_Init();

	CCD_init();

	POINT_COLOR=RED;//设置字体为红色 
	LCD_ShowString(60,50,"Mini STM32");	
	LCD_ShowString(60,70,"CCD TEST");	
	LCD_ShowString(60,90,"Wolfson");
	LCD_ShowString(60,110,"2015/10/24");	
	//显示提示信息
	POINT_COLOR=BLUE;//设置字体为蓝色
//	LCD_ShowString(60,130,"ADC_CH0_VAL:");	      
//	LCD_ShowString(60,150,"ADC_CH0_VOL:0.000V");	      

	POINT_COLOR=RED;
	LCD_DrawLine(60-1, 130, 60-1, 150);
	LCD_DrawLine(60+128, 130, 60+128, 150);
	
	while(1)
	{	
		CCD_reader(p);
		CCD_send(p);
		CCD_display(p);

		LED0=!LED0;
	}
 }

 void CCD_reader(u16 *p)
 {	u8	i;
	CCD_CLK = 0;
	CCD_SI  = 1;
	delay_us(1);
	CCD_CLK = 1;
	CCD_SI  = 0;
	delay_us(1);
	for(i=0;i<128;i++)
	{
		CCD_CLK = 0;
		*p++ = Get_Adc(ADC_Channel_0);
		CCD_CLK = 1;
		delay_us(1);
	}
 }

 void CCD_init(void)
 {
	 GPIO_InitTypeDef  GPIO_InitStructure;
	 	
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	 //使能PA端口时钟
		
	 GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4;				 //端口配置
	 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 //推挽输出
	 GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	 GPIO_Init(GPIOA, &GPIO_InitStructure);
	 GPIO_SetBits(GPIOA,GPIO_Pin_3 | GPIO_Pin_4);						 //PA.1 PA.3 输出高

 }
 
 void CCD_display(u16 *p)
 {	int	i;
 	for(i=127;i>=0;i--)
	{
		if(p[i]>400)
		{
			POINT_COLOR=WHITE;
			LCD_DrawLine(60+i, 130, 60+i, 150);
		}
		else
		{
			POINT_COLOR=BLUE;
			LCD_DrawLine(60+i, 130, 60+i, 150);
		}
	}
 }

 void CCD_send(u16 *p)
 {	u8	i;
 	putchar('T');
	for(i=0;i<128;i++)
	{
		putchar(p[i]>>8);		//发送高八位
		putchar(p[i]&0x00FF);	//发送低八位
	}
 }
