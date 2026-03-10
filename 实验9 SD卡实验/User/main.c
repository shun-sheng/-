/**
 ****************************************************************************************************
 * @file        main.c
 * @version     V1.0
 * @brief       SD卡 实验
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
#include "./MALLOC/malloc.h"
#include "./BSP/SDIO/sd_conf.h"
  

/**
 * @brief       测试SD卡的读取
 * @note        从secaddr地址开始,读取seccnt个扇区的数据
 * @param       secaddr : 扇区地址
 * @param       seccnt  : 扇区数
 * @retval      无
 */
void sd_test_read(uint32_t secaddr, uint32_t seccnt)
{  
    sd_error_enum status = SD_OK;
    uint32_t i;
    uint8_t *buf;
  
    buf = mymalloc(SRAMIN, seccnt * 512);          /* 申请内存,从内部SRAM申请内存 */
    status = sd_read_disk(buf, secaddr, seccnt);   /* 读取secaddr扇区开始的内容 */
  
    if (SD_OK == status)
    {  
		   	printf("%s\r\n", "USART0 Sending Data...");
        printf("SECTOR %d DATA:\r\n", secaddr);
       
        for (i = 0; i < seccnt * 512; i++)
        {
            printf("%x ", buf[i]);                 /* 打印secaddr开始的扇区数据 */
        }
        
        printf("\r\nDATA ENDED\r\n");
				printf("%s\r\n", "USART0 Send Data Over!");
    }
    else
    {
        printf("err:%d\r\n", status);
			  printf("%s\r\n", "SD read Failure!      ");
    }

    myfree(SRAMIN, buf);                           /* 释放内存 */
}

/**
 * @brief       测试SD卡的写入
 * @note        从secaddr地址开始,写入seccnt个扇区的数据
 *              慎用!! 最好写全是0XFF的扇区,否则可能损坏SD卡.
 *
 * @param       secaddr : 扇区地址
 * @param       seccnt  : 扇区数
 * @retval      无
 */
void sd_test_write(uint32_t secaddr, uint32_t seccnt)
{
    sd_error_enum status = SD_OK;
    uint32_t i;
    uint8_t *buf;
    buf = mymalloc(SRAMIN, seccnt * 512);   /* 从内部SRAM申请内存 */

    for (i = 0; i < seccnt * 512; i++)      /* 初始化写入的数据,是3的倍数. */
    {
        buf[i] = i * 3;
    }

    status = sd_write_disk(buf, secaddr, seccnt); /* 从secaddr扇区开始写入seccnt个扇区内容 */

    if (SD_OK == status)
    {
        printf("Write over!\r\n");
    }
    else 
    {
        printf("err:%d\r\n", status);
    }

    myfree(SRAMIN, buf);   /* 释放内存 */
}

int main(void)
{  
    uint8_t t = 0;
    uint8_t key;
  
    delay_init(240);                        /* 延时初始化 */
    usart_init(115200);                     /* 初始化USART */
    usmart_init(120);	                      /* 初始化USMART */    
    led_init();							                /* 初始化LED */   
    key_init();                             /* 初始化按键 */

    my_mem_init(SRAMIN);                    /* 初始化内部SRAM内存池 */
    my_mem_init(SRAMTCM);                   /* 初始化TCMSRAM内存池 */

    while (SD_OK != sdio_sd_init())         /* 检测不到SD卡 */
    {
			printf("%s\r\n","SD Card Error!");
			delay_ms(500);
			printf("%s\r\n","Please Check!");
			delay_ms(500);
      LED1_TOGGLE();                      /* LED1闪烁 */
    }
        
    /* 打印SD卡相关信息 */
    card_info_get();
    
    /* 检测SD卡成功 */
		printf("%s\r\n","SD Card OK");
		printf("SD Card Size: %d MB\r\n",sd_card_capacity_get() >> 10);
    
    while (1)
    {        
        key = key_scan(0);        /* 不支持连按 */
      
        if (key == KEY1_PRES)     /* KEY1按下 */
        {
            sd_test_read(0, 1);   /* 从0扇区读取1*512字节的内容 */
        }
      
        t++;
        delay_ms(10);
        
        if (t == 20)
        {
            t = 0;            
            LED1_TOGGLE();        /* LED1闪烁 */
        }   
    }
}


