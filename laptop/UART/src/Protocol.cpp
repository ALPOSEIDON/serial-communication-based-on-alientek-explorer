#include "Protocol.h"
#include <stdio.h>
#include <stdint.h>
// #include "imgDecode.h"


bool Serial128::Init(const char* Ipname)
{
	this->mymethod = CubeRestore;
	return hserial.createCOM(Ipname);
}



bool Serial128::WaitForStart(void)
{	
	if (ReadOneFrame() == true)
	{
		if (FrameToData() == 0x00)
		{
			return (dataFrame.cmd == 0x00);
		}
	}
	else
	{
		printf("数据读取失败！\n");
		return false;
	}
}


/**
* @brief 从缓冲区读取 128 字节的数据到串口类的缓冲区内
*/
bool Serial128::ReadOneFrame(void)
{
	unsigned long byteshasread = 0;
	int timeouts = 0;

	hserial.bytesRead = 0;

	while (byteshasread < FRAME_SIZE)
	{
		// 超时校验
		if (timeouts >= 10 && timeouts % 10 == 0)
		{
			printf("串口读取超时！\n");
			// return false;
		}
		timeouts += 1;

		hserial.readCOM(FRAME_SIZE - byteshasread, byteshasread);
		byteshasread += hserial.bytesRead;
	}
	// 校验  需要用类型强制转换吗？？？
	if (byteshasread == FRAME_SIZE)
	{
		return true;
	}
	else
	{
		printf("超长度！\n");
		return false;
	}
}
/**
* @brief 向串口中写 128 个字节的数据，只需给定需要的 frame ，不用包含首位，并且自动计算校验
*/
void Serial128::WriteOneFrame(Frame128_t* frame)
{
	Frame128ToBuffer(write_buffer, frame);

	for (int i = 0; i < 128; i++)
	{
		printf("%d：0x%x\n", i+1, write_buffer[i]);
	}

	unsigned long byteshaswritten = 0;
	int timeouts = 0;

	hserial.bytesWritten = 0;
	while (byteshaswritten < FRAME_SIZE)
	{
		// 超时校验
		if (timeouts >= 10 && timeouts % 10 == 0)
		{
			printf("串口写入超时！\n");
			// return false;
			if (timeouts > 1000)
			{
				return;
			}
		}
		timeouts += 1;

		hserial.writeCOM(write_buffer + byteshaswritten, FRAME_SIZE - byteshaswritten);
		byteshaswritten += hserial.bytesWritten;
	}
}



/**
* @brief 将串口类的缓冲区中的128字节解析到 dataFrame 里
*/
uint8_t Serial128::FrameToData(void)
{
	// 此时长度校验已经做完了
	return Frame128_data_receive(hserial.buffer, &dataFrame);
}

// 数据处理和ACK发送最好放在一起


/**
* @brief 识别指令：0x22, 
*/
void Serial128::CmdAnalyze(void)
{
	if (ReadOneFrame() == true)
	{
		if (FrameToData() == 0x00)	// 数据正常发送
		{
			switch (dataFrame.cmd)
			{
			case 0x22:
				isPictureSending = true;
				imgBuffer.clear();
				printf("开始进行图片传输。\n");
				PictureReceiving();
				printf("图片传输结束，准备解析图片\n");
				break;
			}
			// 处理结束后返回 OK 信号
		}
		else						// 数据异常发送
		{
			// 返回异常数据标志
		}
	}
	else
	{
		printf("数据读取失败！\n");
		// 其实这个应该大概率用不到
	}
}






// PictureREC
void Serial128::PictureReceiving(void)
{
	bool isloopgoing = true;
	while (isloopgoing)
	{
		if (ReadOneFrame() == true)
		{
			if (FrameToData() == 0x00)	// 数据正常发送
			{
				printf("%d\n", dataFrame.cmd);
				switch (dataFrame.cmd)
				{
				case 0xFF:				// 上一帧数据发送失败
					printf("解析到数据传输错误，准备重新发送数据\n");
					// 发送数据异常信息

					break;
				case 0x22:				// 图片数据开始发送	实际上应该没有这个，只有数据发送失败、成功、图片传输结束
					isPictureSending = true;
					imgBuffer.clear();
					break;
				case 0x33:				// 图片数据结束发送
					printf("一张图片发送成功！\n");
					isPictureSending = false;
					isloopgoing = false;
					// 开始解析图片


					break;
				case 0x11:				// 图片数据发送
					for (int i = 0; i < (int)(dataFrame.length); i++)
					{
						imgBuffer.push_back((dataFrame.data[i]));
					}
					printf("一共写入 %d 个有效字节，帧序列号：%d\n", (int)(dataFrame.length), (int)(dataFrame.sequence));
					break;
				}
				// 处理结束后返回 OK 信号
			}
			else						// 数据异常发送
			{
				printf("数据校验失败，cmd: %d， 帧序列号：%d\n", dataFrame.cmd, (int)(dataFrame.sequence));
			}
		}
		else
		{
			printf("数据读取失败！\n");
			// 其实这个应该大概率用不到
		}
	}
}

void Serial128::CmdSending(uint8_t cmd ,const uint8_t* data, uint8_t len)
{
	dataFrame.cmd = cmd;
	dataFrame.length = len;

	if (data == NULL || len <= 0 || len > DATA_LENGTH)
	{
		for (int i = 0; i < len; i++)
		{
			dataFrame.data[i] = data[i];
		}
	}

	WriteOneFrame(&dataFrame);

	uint8_t mask = 0x0D;
	hserial.writeCOM(&mask, 1);
	mask = 0x0A;
	hserial.writeCOM(&mask, 1);
	printf("指令写入成功！\n");
}

