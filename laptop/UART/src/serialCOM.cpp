#include "serialCOM.h"
#include <stdio.h>


/**
* @brief 析构函数，可以自动关闭串口
*/
SerialCOM::~SerialCOM()
{
	// 关闭串口通信
	if (this->isSerialConnected == true)
	{
		CloseHandle(this->hcom);
	}
	this->isSerialConnected = false;
}


bool SerialCOM::createCOM(const char* Ipname)
{
	/* FILE_ATTRIBUTE_NORMAL 为同步 ， FILE_FLAG_OVERLAPPED为异步 */
	this->hcom = CreateFileA(Ipname, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL, NULL);
	// printf("1");
	if (this->hcom != INVALID_HANDLE_VALUE)
	{
		// 获取并且修改 DCB 结构体
		this->SerialInfo = { 0 };
		// printf("获取 DCB 结构体 ...\n");
		this->hsuccess = GetCommState(this->hcom, &(this->SerialInfo));
		CHECK_ERROR(this->hsuccess, "DCB结构体获取失败！");
		// 配置串口参数
		this->SerialInfo.DCBlength = sizeof(DCB);
		// 波特率可以根据实际修改
		this->SerialInfo.BaudRate = CBR_115200;				// 波特率 115200
		this->SerialInfo.ByteSize = 8;						// 数据位 8
		this->SerialInfo.Parity = NOPARITY;					// 无校验
		this->SerialInfo.StopBits = ONESTOPBIT;				// 1个停止位
		// 流控制设置
		this->SerialInfo.fBinary = TRUE;					// 二进制模式
		this->SerialInfo.fParity = FALSE;					// 不进行奇偶校验
		this->SerialInfo.fOutxCtsFlow = FALSE;				// 不监视CTS输出流控制
		this->SerialInfo.fOutxDsrFlow = FALSE;				// 不监视DSR输出流控制
		this->SerialInfo.fDtrControl = DTR_CONTROL_ENABLE;  // 启用DTR
		this->SerialInfo.fDsrSensitivity = FALSE;			// 不敏感于DSR
		this->SerialInfo.fTXContinueOnXoff = TRUE;			// XOFF后继续发送
		this->SerialInfo.fOutX = FALSE;						// 不启用XON/XOFF输出流控制
		this->SerialInfo.fInX = FALSE;						// 不启用XON/XOFF输入流控制
		this->SerialInfo.fErrorChar = FALSE;				// 不启用错误字符替换
		this->SerialInfo.fNull = FALSE;						// 不过滤NULL字符
		this->SerialInfo.fRtsControl = RTS_CONTROL_ENABLE;  // 启用RTS
		this->SerialInfo.fAbortOnError = FALSE;				// 出错时不终止读写操作
		this->hsuccess = SetCommState(this->hcom, &(this->SerialInfo));
		CHECK_ERROR(this->hsuccess, "DCB结构体配置失败！");

		// 配置超时
		// 同步读取模式
		this->timeouts.ReadIntervalTimeout = 50;			// 字符间最大间隔50ms
		this->timeouts.ReadTotalTimeoutConstant = 50;		// 每次读取额外等待50ms
		this->timeouts.ReadTotalTimeoutMultiplier = 10;		// 每字节等待10ms
		this->timeouts.WriteTotalTimeoutConstant = 50;		// 写入固定超时
		this->timeouts.WriteTotalTimeoutMultiplier = 10;	// 每字节写入超时
		this->hsuccess = SetCommTimeouts(this->hcom, &(this->timeouts));
		CHECK_ERROR(this->hsuccess, "超时设置失败！");

		this->hsuccess = SetupComm(this->hcom, 1024, 1024);					// 输入输出缓冲区各1KB
		CHECK_ERROR(this->hsuccess, "缓冲区设置失败！");

		// 清空缓冲区
		this->hsuccess = PurgeComm(this->hcom, PURGE_RXCLEAR | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_TXABORT);
		CHECK_ERROR(this->hsuccess, "缓冲清空失败！");

		/* ReadFile(hCom, buffer, 128, &NumOfRead, NULL);  读取函数写法 */ 
		this->isSerialConnected = true;
		return true;
	}
	this->isSerialConnected = false;
	return false;
}

/*
* @brief 读取固定长度 len 的数据，同时可以指定从指定位置读取赋值，默认从 0 ，也就是开始读数
*/
void SerialCOM::readCOM(DWORD len, int Start)
{
	hsuccess = ReadFile(hcom, buffer + Start, len, &bytesRead, NULL);
	if (hsuccess && bytesRead > 0) 
	{
		buffer[bytesRead] = '\0';  // 字符串终止符
		printf("接收到 %d 字节\n", bytesRead);
	}
}


void SerialCOM::writeCOM(uint8_t* sendData, DWORD len)
{
	// const char* sendData = "Hello, Serial Port!\r\n"; 最好用\r\n结尾
	// len = strlen(sendData)一般可以这么输入
	hsuccess = WriteFile(hcom, sendData, len, &bytesWritten, NULL);
	if (hsuccess) 
	{
		printf("成功发送 %d 字节\n", bytesWritten);
	}
}

