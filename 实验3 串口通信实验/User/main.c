/**
 ****************************************************************************************************
 * @file        main.c
 * @version     V1.0
 * @brief       串口通信 实验
 ****************************************************************************************************
 * @attention   Waiken-Smart 慧勤智远
 *
 * 实验平台:    GD32F470VET6
 *
 ****************************************************************************************************
 */
 
#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"


int main(void)
{
    uint8_t t;
		uint8_t len;	
	  uint16_t times = 0;
  
    delay_init(240);                        /* 延时初始化 */
    usart_init(115200);                     /* 初始化USART */
    led_init();							                /* 初始化LED */   
    
    while (1)
    {        
        if (g_usart_rx_sta & 0x8000)        /* 接收完了一次数据 */
				{					    
            len = g_usart_rx_sta & 0x3fff;  /* 得到此次接收到的数据长度 */
            printf("\r\n您发送的消息为:\r\n");
          
            for (t = 0; t < len; t++)
            {
                while(RESET == usart_flag_get(USART_UX, USART_FLAG_TC)); /* 等待发送完成 */
              
                usart_data_transmit(USART_UX, g_usart_rx_buf[t]);        /* 发送接收到的数据 */                
            }
            
            printf("\r\n\r\n");             /* 插入换行 */  
            g_usart_rx_sta = 0;
				}
        else
				{
            times++;
          
            if (times % 5000 == 0)
            {
                printf("\r\n西门子杯 GD32F4开发板 串口实验\r\n");
                printf("慧勤智远@Waiken-Smart\r\n\r\n\r\n");
            }
            
            if (times % 200 == 0)
            {
                printf("请输入数据,以回车键结束\r\n");  
            }
            
            if (times % 30 == 0) 
            {
                LED1_TOGGLE(); /* 闪烁LED1,提示系统正在运行. */
            }
            
            delay_ms(10);   
				} 
    }
}


