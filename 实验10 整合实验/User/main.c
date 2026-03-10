/**
 ****************************************************************************************************
 * @file        main.c
 * @version     V1.0
 * @brief       整合实验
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
#include "./BSP/KEY/key.h"
#include "./BSP/RTC/rtc.h"
#include "./BSP/ADC/adc.h"
#include "./BSP/SDIO/sd_conf.h"
#include "./BSP/NORFLASH/norflash.h"


/**
 * @brief       OLED实验
 * @param       无
 * @retval      无
 */
void Oled_Display(void)
{
	uint8_t key;
	
	while(1)
	{
		OLED_Show_Font(16,8,0);								  /* 西 */
		OLED_Show_Font(16+24,8,1);							/* 门 */
		OLED_Show_Font(16+48,8,2);							/* 子 */
		OLED_Show_Font(16+72,8,3);							/* 杯 */
		oled_refresh_gram();	 									/* 更新显示到OLED */ 	
		
		key = key_scan(0); 
		
		if(key == WKUP_PRES)
		{
			oled_clear();
			return;
		}
	}	
}

/**
 * @brief       RTC实验
 * @param       无
 * @retval      无
 */
void RTC_Display(void)
{
	uint8_t hour, min, sec, ampm;
	uint8_t tbuf[40];
	uint8_t key;
	uint8_t t = 0;
	
	while(1)
	{
		t++;

		if ((t % 10) == 0)                  /* 每100ms更新一次显示数据 */
		{
			rtc_get_time(&hour, &min, &sec, &ampm);
			sprintf((char *)tbuf, "Time:%02d:%02d:%02d\r\n", hour, min, sec);
			oled_show_string(16,8,(char *)tbuf,16);

			oled_refresh_gram();	 									/* 更新显示到OLED */ 	
		}
		
		key = key_scan(0); 
				
		if(key == WKUP_PRES)
		{
			oled_clear();
			return;
		}
	}
		
}

/**
 * @brief       ADC实验
 * @param       无
 * @retval      无
 */
void ADC_Display(void)
{
	uint8_t key;
	uint16_t adcx;
	float temp;

	oled_show_string(24,8,"ADC:0.000V",16);
	
	while(1)
	{
		adcx = adc_get_result_average(ADC_ADCX_CHY, 20);    /* 获取通道CHY的转换值，20次取平均 */

		temp = (float)adcx * (3.3 / 4096);                  /* 获取计算后的带小数的实际电压值(12位分辨率)，比如3.1111 */
		adcx = temp;                                        /* 赋值整数部分给adcx变量，因为adcx为uint16_t整形 */
		oled_show_num(56,8,adcx,1,16);

		temp -= adcx;                                       /* 把已经显示的整数部分去掉，留下小数部分，比如3.1111-3=0.1111 */
		temp *= 1000;                                       /* 小数部分乘以1000，例如：0.1111就转换为111.1，相当于保留三位小数 */
		oled_show_num(72,8,temp,3,16);
		
	  oled_refresh_gram();	 									            /* 更新显示到OLED */ 
		
		key = key_scan(0); 
				
		if(key == WKUP_PRES)
		{
			oled_clear();
			return;
		}
	}
		
}

/**
 * @brief       SD卡实验
 * @param       无
 * @retval      无
 */
void SD_Display(void)
{
	uint8_t key;
	
	while (SD_OK != sdio_sd_init())         /* 检测不到SD卡 */
	{
		oled_show_string(16,8,"SD Card Error!",16);
		oled_refresh_gram();	 									            /* 更新显示到OLED */ 
		
		key = key_scan(0); 
				
		if(key == WKUP_PRES)
		{
			oled_clear();
			return;
		}
	}
		
	while(1)
	{
		/* 检测SD卡成功 */
		oled_show_string(4,4,"SD Card OK",12);
		oled_show_string(4,16,"SD Card Size:     MB",12);
		oled_show_num(4+13*6,16,sd_card_capacity_get() >> 10,5,12);
	  oled_refresh_gram();	 									            /* 更新显示到OLED */ 
		
		key = key_scan(0); 
				
		if(key == WKUP_PRES)
		{
			oled_clear();
			return;
		}
	}
		
}

/* 要写入到SPI FLASH的字符串数组 */
const uint8_t g_text_buf[] = {"GD32F470 SPI TEST"};

#define TEXT_SIZE   sizeof(g_text_buf)      /* TEXT字符串长度 */

/**
 * @brief       SPI FLASH 实验
 * @param       无
 * @retval      无
 */
void SPI_FLASH_Display(void)
{
	uint8_t key;
	uint16_t i = 0;
	uint8_t datatemp[TEXT_SIZE];
	uint8_t rectemp[TEXT_SIZE + 2];
	uint32_t flashsize;
	uint16_t id = 0;

	while (1)    
	{
		id = norflash_read_id();    /* 读取FLASH ID */
	
		if (id == GD25Q40)     
		{
				break;
		}
		
		oled_show_string(4,8,"FLASH Check Failed!",12);
		oled_refresh_gram();	 									            /* 更新显示到OLED */ 
		delay_ms(500);
		oled_clear();

		oled_show_string(4,8,"Please Check!",12);
		oled_refresh_gram();	 									            /* 更新显示到OLED */ 
		delay_ms(500);
		oled_clear();
		
		LED1_TOGGLE();              /* LED1闪烁 */
	}
	
	oled_show_string(4,4,"SPI FLASH Ready!",12);
	oled_show_string(4,16,"KEY1:Write KEY2:Read",12);
	oled_refresh_gram();	 									            /* 更新显示到OLED */ 
	flashsize = 0.5 * 1024 * 1024;   /* FLASH 大小为0.5M字节 */
	
	while(1)
	{

	  oled_refresh_gram();	 									            /* 更新显示到OLED */ 
		
		key = key_scan(0); 
		
		if (key == KEY1_PRES)                                                      /* KEY1按下,写入SPI FLASH */
		{
			oled_clear();
			oled_show_string(4,8,"Start Write FLASH....",12);
			oled_refresh_gram();	 									            /* 更新显示到OLED */ 
			sprintf((char *)datatemp, "%s%d", (char *)g_text_buf, i);
			norflash_write((uint8_t *)datatemp, flashsize - 100, TEXT_SIZE + 2);   /* 从倒数第100个地址处开始,写入(TEXT_SIZE + 2)长度的数据 */
			oled_clear();
			oled_show_string(4,8,"FLASH Write Finished!",12);  
			oled_refresh_gram();
		}

		if (key == KEY2_PRES)                                                      /* KEY2按下,读取字符串并显示 */
		{
			oled_clear();
			oled_show_string(4,8,"Start Read FLASH.... ",12);  
			oled_refresh_gram();

			norflash_read(rectemp, flashsize - 100, TEXT_SIZE + 2);                /* 从倒数第100个地址处开始,读出(TEXT_SIZE + 2)个字节 */

			oled_clear();
			oled_show_string(4,4,"The Data Readed Is:  ",12);  
			oled_show_string(4,16,(char *)rectemp,12);  
			oled_refresh_gram();
		}
		
		i++;

		if (i == 20)
		{
				i = 0; 
		}
				
		if(key == WKUP_PRES)
		{
			oled_clear();
			return;
		}
	}
		
}

/* 要写入到GD32 FLASH的字符串数组 */
const uint8_t g_text_buf1[] = {"GD32F470 FMC TEST"};

#define TEXT_LENTH   sizeof(g_text_buf1)          /* 数组长度 */
  
/* SIZE表示字长(4字节), 大小必须是4的整数倍, 如果不是的话, 强制对齐到4的整数倍 */
#define SIZE   TEXT_LENTH / 4 + ((TEXT_LENTH % 4) ? 1 : 0)

#define FLASH_SAVE_ADDR 0x08010000  /* 设置FLASH 保存地址(必须为4的整数倍，且所在扇区要大于本代码所占用到的扇区.) 
                                       否则,写操作的时候,可能会导致擦除整个扇区,从而引起部分程序丢失.引起死机. */

/**
 * @brief       FMC实验
 * @param       无
 * @retval      无
 */
void FMC_Display(void)
{
	uint8_t key;
	uint16_t i = 0;
	uint8_t datatemp[TEXT_LENTH];

	oled_show_string(4,4,"FMC TEST",12);
	oled_show_string(4,16,"KEY1:Write KEY2:Read",12);
	oled_refresh_gram();	 									            /* 更新显示到OLED */ 
		
	while(1)
	{
		key = key_scan(0); 
		
		if (key == KEY1_PRES)                                                     /* KEY1按下,写入GD32 FLASH */
		{
			oled_clear();
			oled_show_string(4,8,"Start Write FMC....",12);
			oled_refresh_gram();	 									                               /* 更新显示到OLED */ 

			fmc_write_32bit_data(FLASH_SAVE_ADDR, (uint32_t *)g_text_buf1, SIZE);  /* 写入数据 */

			oled_clear();
			oled_show_string(4,8,"FMC Write Finished!",12);
			oled_refresh_gram();	 					
		}

		if (key == KEY2_PRES)                                                     /* KEY2按下,读取字符串并显示 */
		{
			oled_clear();
			oled_show_string(4,8,"Start Read FMC.... ",12);
			oled_refresh_gram();	 

			fmc_read_32bit_data(FLASH_SAVE_ADDR, (uint32_t *)datatemp, SIZE);     /* 读取数据 */      

			oled_clear();
			oled_show_string(4,4,"The Data Readed Is:  ",12);
			oled_show_string(4,16,(char *)datatemp,12);
			oled_refresh_gram();	 
		}
				
		if(key == WKUP_PRES)
		{
			oled_clear();
			return;
		}
	}
}

/**
 * @brief       串口收发实验
 * @param       无
 * @retval      无
 */
void USART_Display(void)
{
	uint8_t t;
	uint8_t len;	
	uint16_t times = 0;

	oled_show_string(24,8,"USART TEST",16);
	oled_refresh_gram();	 									            /* 更新显示到OLED */ 
		
	while(1)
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
						printf("\r\西门子杯 GD32F4开发板 串口实验\r\n");
						printf("慧勤智远@Waiken-Smart\r\n\r\n\r\n");
				}
				
				if (times % 200 == 0)
				{
						printf("请输入数据,以回车键结束\r\n");  
				}			
				
				delay_ms(10);   
		} 				
	}
}

int main(void)
{
    delay_init(240);                        /* 延时初始化 */
	  usart_init(115200);                     /* 初始化USART */
    led_init();							                /* 初始化LED */   
	  key_init();                             /* 初始化按键 */
    oled_init();						                /* 初始化OLED */   
	  adc_init();                             /* 初始化ADC */
	  norflash_init();                        /* 初始化NORFLASH */
    rtc_config();                           /* 初始化RTC */
    rtc_set_wakeup(WAKEUP_CKSPRE, 0);       /* 配置WAKE UP中断,1秒钟中断一次 */	

		Oled_Display();
		RTC_Display();
		ADC_Display();
		SD_Display();
		SPI_FLASH_Display();
		FMC_Display();
	  USART_Display();
	
    while(1)
    {        
        delay_ms(500);
        LED1_TOGGLE();                      /* LED1闪烁 */
    }
}


