/**
 ****************************************************************************************************
 * @file        main.c
 * @version     V1.0
 * @brief       内部FLASH读写 实验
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
#include "./BSP/FMC/fmc.h"


/* 要写入到GD32 FLASH的字符串数组 */
const uint8_t g_text_buf[] = {"GD32F470 FMC TEST"};

#define TEXT_LENTH   sizeof(g_text_buf)          /* 数组长度 */
  
/* SIZE表示字长(4字节), 大小必须是4的整数倍, 如果不是的话, 强制对齐到4的整数倍 */
#define SIZE   TEXT_LENTH / 4 + ((TEXT_LENTH % 4) ? 1 : 0)

#define FLASH_SAVE_ADDR 0x08010000  /* 设置FLASH 保存地址(必须为4的整数倍，且所在扇区要大于本代码所占用到的扇区.) 
                                       否则,写操作的时候,可能会导致擦除整个扇区,从而引起部分程序丢失.引起死机. */
  

int main(void)
{  
    uint8_t key;
    uint16_t i = 0;
    uint8_t datatemp[TEXT_LENTH];
  
    delay_init(240);                        /* 延时初始化 */
    usart_init(115200);                     /* 初始化USART */
    usmart_init(120);	                      /* 初始化USMART */    
    led_init();							                /* 初始化LED */   
    key_init();                             /* 初始化按键 */

    while (1)
    {        
        key = key_scan(0);                                                        /* 按键扫描 */

        if (key == KEY1_PRES)                                                     /* KEY1按下,写入GD32 FLASH */
        {
					  printf("%s\r\n","Start Write FMC....");	
            fmc_write_32bit_data(FLASH_SAVE_ADDR, (uint32_t *)g_text_buf, SIZE);  /* 写入数据 */
            printf("%s\r\n","FMC Write Finished!");							
        }

        if (key == KEY2_PRES)                                                     /* KEY2按下,读取字符串并显示 */
        {
					  printf("%s\r\n","Start Read FMC.... ");	
            fmc_read_32bit_data(FLASH_SAVE_ADDR, (uint32_t *)datatemp, SIZE);     /* 读取数据 */      
            printf("The Data Readed Is：%s\r\n",(char *)datatemp);					
        }

        i++;
        delay_ms(10);
        
        if (i == 20)
        {
            LED1_TOGGLE();                                                        /* LED1闪烁，提示系统正在运行 */
            i = 0;
        }
    }
}


