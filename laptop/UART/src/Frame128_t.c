#include "Frame128_t.h"
#include <stdio.h>


/* Modbus CRC16 - 位操作实现 | 但是计算较慢，未来可以升级为查表 */
/* 建议从最开始一直校验到数据的最后一位 */
uint16_t crc16_modbus_bit(const uint8_t* data, uint16_t length) {
    uint16_t crc = 0xFFFF;  // 初始值
    uint8_t i;

    while (length--) {
        crc ^= *data++;  // 与数据异或

        for (i = 0; i < 8; i++) {
            if (crc & 0x0001) {  // 检查最低位
                crc >>= 1;       // 右移1位
                crc ^= 0xA001;   // 多项式0x8005的反转形式
            }
            else {
                crc >>= 1;       // 右移1位
            }
        }
    }
    return crc;
}


void Frame128ToBuffer(uint8_t* buffer, Frame128_t* myframe)
{
    myframe->header = FRAME_HEAD;
    Frame128PriorToBuffer(buffer, myframe);
    /* 为了传输更高效，只校验数据位 */
    myframe->crc = crc16_modbus_bit(buffer+4, DATA_LENGTH);
    myframe->tail = FRAME_TAIL;
    Frame128LateToBuffer(buffer, myframe);
}


void Frame128PriorToBuffer(uint8_t* buffer, Frame128_t* myframe)
{
    *buffer++ = myframe->header;
    *buffer++ = myframe->cmd;
    *buffer++ = myframe->sequence;
    *buffer++ = myframe->length;
    for (int i = 0; i < DATA_LENGTH; i++)
    {
        buffer[i] = myframe->data[i];
    }
}


void Frame128LateToBuffer(uint8_t* buffer, Frame128_t* myframe)
{
    // 确保 CRC 高位在前的对齐方式 
    buffer[125] = (uint8_t)((myframe->crc & 0xFF00) >> 8);      // uint8_t mycrc_high
    buffer[126] = (uint8_t)((myframe->crc & 0x00FF));     // uint8_t mycrc_low
    buffer[127] = myframe->tail;
}






uint8_t Frame128_data_receive(const uint8_t* buffer, Frame128_t* data_handle)
{
    /* 请确保已经做了长度校验 */
    /* CRC-16 计算，只计算数据 */
    uint16_t c_crc = crc16_modbus_bit(buffer + 4, DATA_LENGTH);     // +0 125

    /* 帧头校验 */
    if (*buffer != FRAME_HEAD)
    {
        printf("帧头 校验错误！FRAME_HEAD：%d\n", *buffer);
        return 0x01;
    }
    /* 帧尾校验 */
    if (buffer[127] != FRAME_TAIL)
    {
        printf("帧尾 校验错误！FRAME_TAIL：%d\n", buffer[127]);
        return 0x02;
    }
    /* CRC-16 校验 */
    data_handle->crc = buffer[125] << 8;
    data_handle->crc |= buffer[126];
    if (data_handle->crc != c_crc)
    {
        printf("CRC-16 校验错误！\n");
        return 0xFF;
    }
    // 接收数据
    data_handle->header = *buffer++;
    data_handle->cmd = *buffer++;
    data_handle->sequence = *buffer++;
    data_handle->length = *buffer++;
    for (int loc = 0; loc < DATA_LENGTH; loc++)
    {
        data_handle->data[loc] = *buffer++;
    }
    buffer++;
    data_handle->tail = *(++buffer);
    
    return 0x00;
}


