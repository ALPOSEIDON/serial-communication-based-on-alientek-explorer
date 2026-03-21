#ifndef PROTOCOL_H
#define PROTOCOL_H

#include "Frame128_t.h"
#include "serialCOM.h"
#include <vector>
#include <iostream>

#define FRAME_SIZE		128
#define CMD_LENGTH		20


extern const uint8_t g_cmd[CMD_LENGTH];


typedef enum
{
	InitOK = 0x00,		// 初始化成功，通讯正常，开始工作。该指令约定只会发送一次
	SendingError = 0xFF,		// 上一帧数据发送失败
	PicturingSending = 0x11,		// 图片数据发送
	PictureStart = 0x22,		// 图片数据开始发送
	PictureEnd = 0x33,		// 图片数据结束发送
	CubeSolvingType = 0x55,		// 改变解魔方算法，实现变成指定样式
	SendingCorrect = 0xEE,		// 数据正常发送 (ACK 回复)
}__MYCMD;

typedef enum
{
	CubeRestore,
	CubeSimulation,
}__CubeSolvingMethod;

class Serial128
{
public:
	std::vector<uint8_t> imgBuffer;
	__CubeSolvingMethod mymethod;

	bool Init(const char* Ipname);
	bool WaitForStart(void);

	bool ReadOneFrame(void);
	void WriteOneFrame(Frame128_t* frame);
	
	void CmdAnalyze(void);
	void PictureReceiving(void);

	void CmdSending(uint8_t cmd, const uint8_t* data = NULL, uint8_t len = 0);
private:
	Frame128_t dataFrame;
	SerialCOM hserial;
	bool isPictureSending;
	
	uint8_t write_buffer[SERIALCOM_BUFFER_LEN];

	uint8_t FrameToData(void);
};

#endif
