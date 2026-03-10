/**
 ****************************************************************************************************
 * @file        main.c
 * @version     V1.0
 * @brief       SPI FLASH 实验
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
#include "./BSP/KEY/key.h"
#include "./BSP/NORFLASH/norflash.h"


/* 要写入到SPI FLASH的字符串数组 */
const uint8_t g_text_buf[] = {"GD32F470 SPI TEST"};

#define TEXT_SIZE   sizeof(g_text_buf)      /* TEXT字符串长度 */
  

int main(void)
{  
    uint8_t key;
    uint16_t i = 0;
    uint8_t datatemp[TEXT_SIZE];
    uint8_t rectemp[TEXT_SIZE + 2];
    uint32_t flashsize;
    uint16_t id = 0;
  
    delay_init(240);                        /* 延时初始化 */
    usart_init(115200);                     /* 初始化USART */
    usmart_init(120);	                      /* 初始化USMART */    
    led_init();							                /* 初始化LED */   
    key_init();                             /* 初始化按键 */
    norflash_init();                        /* 初始化NORFLASH */
    
    while (1)    
    {
        id = norflash_read_id();    /* 读取FLASH ID */
      
        if (id == GD25Q40)     
        {
            break;
        }
				
				/* 检测不到FLASH芯片 */
        printf("%s\r\n","FLASH Check Failed!");
        delay_ms(500);
				printf("%s\r\n","Please Check!");
        delay_ms(500);
        LED1_TOGGLE();              /* LED1闪烁 */
    }

		printf("%s\r\n","SPI FLASH Ready!");
    flashsize = 0.5 * 1024 * 1024;   /* FLASH 大小为0.5M字节 */
    
    while (1)
    {        
        key = key_scan(0);                                                         /* 按键扫描 */

        if (key == KEY1_PRES)                                                      /* KEY1按下,写入SPI FLASH */
        {
					  printf("%s\r\n", "Start Write FLASH....");
            sprintf((char *)datatemp, "%s%d", (char *)g_text_buf, i);
            norflash_write((uint8_t *)datatemp, flashsize - 100, TEXT_SIZE + 2);   /* 从倒数第100个地址处开始,写入(TEXT_SIZE + 2)长度的数据 */
            printf("%s\r\n", "FLASH Write Finished!");
        }

        if (key == KEY2_PRES)                                                      /* KEY2按下,读取字符串并显示 */
        {
					  printf("%s\r\n", "Start Read FLASH.... ");
            norflash_read(rectemp, flashsize - 100, TEXT_SIZE + 2);                /* 从倒数第100个地址处开始,读出(TEXT_SIZE + 2)个字节 */
            printf("读出数据:%s  \r\n", rectemp);
        }

        i++;

        if (i == 20)
        {
            LED1_TOGGLE();      /* LED1闪烁 */
            i = 0; 
        }

        delay_ms(10);
    }
}


