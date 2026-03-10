/**
 ****************************************************************************************************
 * @file        main.c
 * @version     V1.0
 * @brief       单通道ADC采集 实验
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
#include "./BSP/ADC/adc.h"
#include "oled.h"
#include "oledfont.h"


int main(void)
{  
    uint16_t adcx;
    float temp;
  
    delay_init(240);                        /* 延时初始化 */
    usart_init(115200);                     /* 初始化USART */
    led_init();							                /* 初始化LED */   
    adc_init();                             /* 初始化ADC */
    
    while (1)
    {        
        adcx = adc_get_result_average(ADC_ADCX_CHY, 20);    /* 获取通道CHY的转换值，20次取平均 */
 
        temp = (float)adcx * (3.3 / 4096);                  /* 获取计算后的带小数的实际电压值(12位分辨率)，比如3.1111 */
        adcx = temp;                                        /* 赋值整数部分给adcx变量，因为adcx为uint16_t整形 */
				
		  	//printf("ADC: %.2fV\r\n",temp);

        LED1_TOGGLE();
        delay_ms(200);
    }
}


