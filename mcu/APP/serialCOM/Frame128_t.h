/* 固定长度为128字节的帧协议 */
#ifndef FRAME128_T_H
#define FRAME128_T_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define FRAME_SIZE		128						/* 128字节的整个帧长度 */
#define DATA_LENGTH		121	   					/* 数据长度121字节 */
#define FRAME_HEAD		0xAA					/* 帧头 */
#define FRAME_TAIL		0x55					/* 帧尾 */

/* 建议从最开始一直校验到数据 data 的最后一位 */
typedef struct _Frame128_t 
{
	uint8_t header;								/* 帧头 */
	uint8_t cmd;								/* 命令位 */
	uint8_t sequence;							/* 序列号 */
	uint8_t length;								/* 实际数据长度 */
	uint8_t data[DATA_LENGTH];					/* 实际数据 */
	uint16_t crc;								/* CRC16 校验 */
	uint8_t tail;								/* 帧尾 */
}Frame128_t;



/* Modbus CRC16 - 位操作实现 | 但是计算较慢，未来可以升级为查表 */
uint16_t crc16_modbus_bit(const uint8_t* data, uint16_t length);



/** 
* @brief 一次性算完CRC校验并且将全部都存到buffer缓冲中
* @brief 所以请确保 buffer 长度足够，至少128字节。会自动填充头和尾
*/
void Frame128ToBuffer(uint8_t* buffer, Frame128_t* myframe);

/**
* @brief 将数据帧转换到缓冲区，方便计算CRC校验。只转换到 data 的最后一位
* @brief 所以请确保 buffer 长度足够，至少128字节
*/
void Frame128PriorToBuffer(uint8_t* buffer, Frame128_t* myframe);


/**
* @brief 将剩下来的 crc 和 tail 转换到 buffer 中，直接输入buffer就行，函数内已经做了对齐
* @brief 所以请确保 buffer 长度足够，至少128字节
*/
void Frame128LateToBuffer(uint8_t* buffer, Frame128_t* myframe);


/** 
* @brief 检查数据帧是否符合规范，接受最终数据：将 buffer 里的数据解压到 Frame128_t 里
* @param buffer 接收到的数据缓冲，请确保后边能够读取128字节，否则会出错
* @param data_handle 自己定义的结构体句柄用来存储数据
* @return 解析的状态：
* @return 0x00 解析成功； 0x01 没有接收到头； 0x02 没有接收到尾；0xFF 校验错误
*/
uint8_t Frame128_data_receive(const uint8_t* buffer, Frame128_t* data_handle);





#ifdef __cplusplus
}
#endif


#endif
