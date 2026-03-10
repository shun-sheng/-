/**
 ****************************************************************************************************
 * @file        main.c
 * @version     V1.0
 * @brief       按键输入 实验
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
#include "./BSP/KEY/key.h"


int main(void)
{
    uint8_t key;

    delay_init(240);                        /* 延时初始化 */
    led_init();							                /* 初始化LED */   
    key_init();                             /* 初始化按键 */
    LED1(1);                                /* 点亮LED1 */ 
	  LED2(1);                                /* 点亮LED2 */ 
	  LED3(1);                                /* 点亮LED3 */ 
  
    while(1)
    {        
        key = key_scan(0);                  /* 按键扫描得到键值:0:不支持连续按;1:支持连续按 */
      
        if (key)
        {
            switch (key)
            {
                case KEY1_PRES:             /* 控制LED1翻转 */
                    LED1_TOGGLE();          /* LED1状态取反 */ 
                    delay_ms(100);
                    break;
								
								case KEY2_PRES:             /* 控制LED2翻转 */
                    LED2_TOGGLE();          /* LED2状态取反 */ 
                    delay_ms(100);
                    break;
								 
							  case KEY3_PRES:             /* 控制LED3翻转 */
                    LED3_TOGGLE();          /* LED3状态取反 */ 
                    delay_ms(100);
                    break;
									
							  case KEY4_PRES:             /* 控制LED4翻转 */
                    LED4_TOGGLE();          /* LED4状态取反 */ 
                    delay_ms(100);
                    break;
									 
							  case KEY5_PRES:             /* 控制LED5翻转 */
                    LED5_TOGGLE();          /* LED5状态取反 */ 
                    delay_ms(100);
                    break;
										
								case KEY6_PRES:             /* 控制LED6翻转 */
                    LED6_TOGGLE();          /* LED6状态取反 */ 
                    delay_ms(100);
                    break;
            } 
        }
        else
        {
            delay_ms(10);
        }
    }
}


