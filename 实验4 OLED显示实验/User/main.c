/**
 ****************************************************************************************************
 * @file        main.c
 * @version     V1.0
 * @brief       OLED 实验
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
#include "./BSP/OLED/oled.h"


void Oled_Display(void)
{
		printf("OLED TEST\r\n");
		OLED_Show_Font(16,4,0);								  /* 西 */
		OLED_Show_Font(16+24,4,1);							/* 门 */
		OLED_Show_Font(16+48,4,2);							/* 子 */
		OLED_Show_Font(16+72,4,3);							/* 杯 */
		oled_refresh_gram();	 									/* 更新显示到OLED */ 	
}

int main(void)
{
    delay_init(240);                        /* 延时初始化 */
	  usart_init(115200);                     /* 初始化USART */
    led_init();							                /* 初始化LED */   
    oled_init();						                /* 初始化OLED */      
		oled_show_string(1,1,"HELLO",16);
		oled_refresh_gram();
    //Oled_Display();
	
    while(1)
    {        
        delay_ms(500);
        LED1_TOGGLE();                      /* LED1闪烁 */
    }
}


