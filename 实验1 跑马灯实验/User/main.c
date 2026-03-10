/**
 ****************************************************************************************************
 * @file        main.c
 * @version     V1.0
 * @brief       跑马灯 实验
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
    delay_init(240);                        /* 延时初始化 */
    led_init();							                /* 初始化LED */   
    
    while(1)
    {        
        LED1(1);                            /* LED1 亮 */
			  delay_ms(200);
        LED1(0);                            /* LED1 灭 */ 
        
        LED2(1);                            /* LED2 亮 */
			  delay_ms(200);
        LED2(0);                            /* LED2 灭 */ 
        
			  LED3(1);                            /* LED3 亮 */
			  delay_ms(200);
        LED3(0);                            /* LED3 灭 */ 
        
        LED4(1);                            /* LED4 亮 */
			  delay_ms(200);
        LED4(0);                            /* LED4 灭 */ 
        
			  LED5(1);                            /* LED5 亮 */
			  delay_ms(200);
        LED5(0);                            /* LED5 灭 */ 
       
        LED6(1);                            /* LED6 亮 */
				delay_ms(200);
        LED6(0);                            /* LED6 灭 */ 
        
    }
}


