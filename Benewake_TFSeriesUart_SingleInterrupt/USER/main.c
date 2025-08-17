#include "delay.h"
#include "sys.h"
#include "usart.h"
 
 
/************************************************
 ALIENTEK战舰STM32开发板实验4
 串口实验 
 技术支持：www.openedv.com
 淘宝店铺：http://eboard.taobao.com 
 关注微信公众平台微信号："正点原子"，免费获取STM32资料。
 广州市星翼电子科技有限公司  
 作者：正点原子 @ALIENTEK
************************************************/

typedef struct {

	uint16_t Dist;
	uint16_t AMP;
	uint8_t RecieveFlag;

}lidar;

lidar BenewakeLidar;

 int main(void)
 {		
// 	u16 t;  
//	u16 len;	

	delay_init();	    	 //延时函数初始化	  
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); //设置NVIC中断分组2:2位抢占优先级，2位响应优先级
	uart1_init(115200);	 //串口初始化为115200
	uart2_init(115200);	 //串口初始化为115200
	printf("\r\nBenewake TFlidar Test Demo:\r\n\r\n");
 	while(1)
	{
		if(BenewakeLidar.RecieveFlag == 1){
			BenewakeLidar.RecieveFlag = 0;
			printf("lidar:measure:%4d,threshold:%4d\r\n", 
						BenewakeLidar.Dist, BenewakeLidar.AMP);
			USART2_RX_STA=0;
		}
	}	 
 }
 
 
 void USART2_IRQHandler(void)                	//串口1中断服务程序
	{
	u8 Res;
		uint8_t checksum;
#if SYSTEM_SUPPORT_OS 		//如果SYSTEM_SUPPORT_OS为真，则需要支持OS.
	OSIntEnter();    
#endif
	if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)  //接收中断(接收到的数据必须是0x0d 0x0a结尾)
		{
		Res =USART_ReceiveData(USART2);	//读取接收到的数据
			
			if(USART2_RX_STA == 1 && USART2_RX_BUF[0] != 0x59)
			{
				USART2_RX_STA = 0;
			}else if(USART2_RX_STA == 2 && USART2_RX_BUF[1] != 0x59)
			{
				USART2_RX_STA = 0;
			}else if(USART2_RX_STA  == 9)
			{
				USART2_RX_STA = 0;
				checksum = USART2_RX_BUF[0] + USART2_RX_BUF[1] + USART2_RX_BUF[2] + USART2_RX_BUF[3] + USART2_RX_BUF[4]
				+ USART2_RX_BUF[5] + USART2_RX_BUF[6] + USART2_RX_BUF[7];
				if(USART2_RX_BUF[8] == checksum){
					BenewakeLidar.Dist = USART2_RX_BUF[2]|(USART2_RX_BUF[3]<<8);
					BenewakeLidar.AMP  = USART2_RX_BUF[4]|(USART2_RX_BUF[5]<<8);
					BenewakeLidar.RecieveFlag = 1;
				}
			}else {
				USART2_RX_BUF[USART2_RX_STA]=Res ;
				USART2_RX_STA++;
			}
		
  		 
     } 
#if SYSTEM_SUPPORT_OS 	//如果SYSTEM_SUPPORT_OS为真，则需要支持OS.
	OSIntExit();  											 
#endif
} 

