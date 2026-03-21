#include "Protocol.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include <string.h>

/* 帧大小为128字节的帧协议 */
/* 默认使用 UART1 进行通信 */

Frame128_t g_data_frame;

void Protocol_Init(void)
{
    // 初始化 DMA 传输和中断

}



void SendStartSignal(void)
{
    g_data_frame.cmd = 0x00;
    Frame128ToBuffer(g_tx_buffer, &g_data_frame);

    HAL_UART_Transmit(&g_uart1_handle,(uint8_t*)g_tx_buffer,FRAME_SIZE,1000);       /* 发送接收到的数据 */
    while(__HAL_UART_GET_FLAG(&g_uart1_handle,UART_FLAG_TC)!=SET);                  /* 等待发送结束 */
}



/**
 * @brief       从缓冲区p 传输 len 长度的数据
 * @param p     缓冲区指针
 * @param len   需要传输的数据长度
 */
void PictureSending(const uint8_t* p, uint32_t len)
{
    uint32_t i = 0;
	
	// HAL_StatusTypeDef summary;

    SendPictureStart();         // 开始发送图片指令

    for(; i + DATA_LENGTH <= len; i += DATA_LENGTH)
    {
        Frame128ToBufferPicture(p+i, (uint8_t)DATA_LENGTH, i / DATA_LENGTH);
    }
    // 如果还有一部分没有传输完毕  i == len 才表示发完
    if(i < len)
    {
        Frame128ToBufferPicture(p+i, (uint8_t)(len - i), i / DATA_LENGTH);
    }
    SendPictureEnd();           // 结束发送指令
}

/**
 * @brief   向电脑端发送信息，表示下位机开始传输一张图片
 */
void SendPictureStart(void)
{
    g_data_frame.cmd = 0x22;
    Frame128ToBuffer(g_tx_buffer, &g_data_frame);

    for (uint8_t index = 0; index < FRAME_SIZE; index++)
	{
		USART1->DR = g_tx_buffer[index];
		while ((USART1->SR & 0x40) == 0);
	}
}

/**
 * @brief   向电脑端发送信息，表示下位机结束传输图片
 */
void SendPictureEnd(void)
{
    g_data_frame.cmd = 0x33;
    Frame128ToBuffer(g_tx_buffer, &g_data_frame);

    for (uint8_t index = 0; index < FRAME_SIZE; index++)
	{
		USART1->DR = g_tx_buffer[index];
		while ((USART1->SR & 0x40) == 0);
	}
}

/**
 * @brief           优化了Frame128ToBuffer函数，不再需要搬运数据，只不过将CRC-16校验范围缩减到只在数据内进行
 * @param p         需要传输的图片指针，函数将以 p 为起点发送数据
 * @param len       需要发送的图片的长度
 * @param sequence  当前数据帧的序列号
 */
void Frame128ToBufferPicture(const uint8_t* p, uint8_t len, uint8_t sequence)
{
    /* 直接读取计算，只要缓冲区足够大就不会越界 */
    g_data_frame.crc = crc16_modbus_bit(p, (uint8_t)DATA_LENGTH);

    /* 发送帧头 */
    USART1->DR = FRAME_HEAD;
    while ((USART1->SR & 0x40) == 0);

    /* 发送图片传输指令 */
    USART1->DR = 0x11;                              /* 图片传输的指令 */
    while ((USART1->SR & 0x40) == 0);
    
    /* 发送序列 */
    USART1->DR = sequence;
    while ((USART1->SR & 0x40) == 0);

    /* 发送长度 */
    USART1->DR = len;
    while ((USART1->SR & 0x40) == 0);

    /* 发送图片数据 */
    for (uint8_t index = 0; index < DATA_LENGTH; index++)
    {
        USART1->DR = p[index];
        while ((USART1->SR & 0x40) == 0);
    }

    /* 发送CRC-16校验高位 */
    USART1->DR = (uint8_t)((g_data_frame.crc & 0xFF00) >> 8);
    while ((USART1->SR & 0x40) == 0);

    /* 发送CRC-16校验低位 */
    USART1->DR = (uint8_t)((g_data_frame.crc & 0x00FF));
    while ((USART1->SR & 0x40) == 0);

    /* 发送帧尾 */
    USART1->DR = FRAME_TAIL;
    while ((USART1->SR & 0x40) == 0);
}
