/**
 ****************************************************************************************************
 * @file        main.c
 * @version     V1.0
 * @brief       RTC 实验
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
#include "./USMART/usmart.h"
#include "./BSP/RTC/rtc.h"


int main(void)
{  
    uint8_t hour, min, sec, ampm;
    uint8_t year, month, date, week;
    uint8_t tbuf[40];
    uint8_t t = 0;
  
    delay_init(240);                        /* 延时初始化 */
    usart_init(115200);                     /* 初始化USART */
    usmart_init(120);	                      /* 初始化USMART */
    led_init();							                /* 初始化LED */   
    rtc_config();                           /* 初始化RTC */
    rtc_set_wakeup(WAKEUP_CKSPRE, 0);       /* 配置WAKE UP中断,1秒钟中断一次 */
  
    while (1)
    {        
        t++;

        if ((t % 10) == 0)                  /* 每100ms更新一次显示数据 */
        {
					rtc_get_time(&hour, &min, &sec, &ampm);
					printf("Time:%02d:%02d:%02d\r\n",hour, min, sec);

					rtc_get_date(&year, &month, &date, &week);
					printf("Date:20%02d-%02d-%02d\r\n",year, month, date);


					printf("Week:%d\r\n",week);
        }

        if ((t % 20) == 0)
        {
            LED1_TOGGLE();                  /* 每200ms,翻转一次LED1 */
        }

        delay_ms(10);
    }
}


