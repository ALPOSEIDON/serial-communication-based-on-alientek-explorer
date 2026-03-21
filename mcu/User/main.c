/**
 ****************************************************************************************************
 * @file        main.c
 * @author      正点原子团队(ALIENTEK)
 * @version     V1.0
 * @date        2022-06-21
 * @brief       ATK-MC5640模块测试实验（JPEG）
 * @license     Copyright (c) 2020-2032, 广州市星翼电子科技有限公司
 ****************************************************************************************************
 * @attention
 *
 * 实验平台:正点原子 探索者 F407开发板
 * 在线视频:www.yuanzige.com
 * 技术论坛:www.openedv.com
 * 公司网址:www.alientek.com
 * 购买地址:openedv.taobao.com
 *
 ****************************************************************************************************
 */

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/usart/usart.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "./BSP/LCD/lcd.h"
#include "./BSP/ATK_MC5640/OV5640.h"
#include "Protocol.h"
#include <stdio.h>



/* 本工程仅使用USART1发送图片数据，因此不使用printf打印控制信息 */

/**
 * @brief       显示实验信息
 */
void show_mesg(void)
{
    /* LCD显示实验信息 */
    lcd_show_string(10, 10, 480, 32, 32, "STM32-F407ZGTX", BLACK);
    lcd_show_string(10, 47, 480, 32, 32, "Rubik's Cube Robot", BLACK);
    lcd_show_string(10, 84, 480, 32, 32, "ALPOSEIDON", BLACK);
}

void InitializingOK(void)
{
    lcd_show_string(10, 121, 480, 32, 32, "Peripheral Initializing OK!", RED);
    lcd_show_string(10, 158, 480, 32, 32, "Press KEY-UP to start", RED);
    lcd_show_string(10, 195, 480, 32, 32, "Press KEY-0 to send pictures", RED);
}


int main(void)
{
    uint8_t len;
    uint8_t keys;
    uint32_t times = 0;

    HAL_Init();                         /* 初始化HAL库 */
    sys_stm32_clock_init(336, 8, 2, 7); /* 设置时钟,168Mhz */
    delay_init(168);                    /* 延时初始化 */
    usart_init(115200);                 /* 串口初始化为115200 */
    led_init();                         /* 初始化LED */
    key_init();                         /* 初始化按键 */
    lcd_init();                         /* 初始化LCD */
    show_mesg();                        /* 显示控制信息 */
    OV5640_Init();                      /* 初始化OV5640摄像机 */
    
    InitializingOK();
    while(1)
    {
        keys = key_scan(0);

        if(keys == WKUP_PRES)
        {
            SendStartSignal();
        }

        if(keys == KEY0_PRES)
        {
            CatchingOnePicture();
        }

        if (g_usart_rx_sta & 0x8000)         /* 接收到了数据 */
        {
            len = g_usart_rx_sta & 0x3fff;  /* 得到此次接收到的数据长度 */

            if(len == FRAME_SIZE)
            {
                /* 接受的数据传输无误 */
                if(Frame128_data_receive(g_usart_rx_buf, &g_data_frame) == 0x00)
                {
                    LED1_TOGGLE();
                    g_data_frame.data[g_data_frame.length] = 0;
                    lcd_show_string(10, 232, 480, 32, 32, (char*)g_data_frame.data, RED);
                }
            }

            g_usart_rx_sta = 0;
        }

        if(times % 50 == 0)
        {
            LED0_TOGGLE();
        }

        delay_ms(20);
        times++;
    }
}
