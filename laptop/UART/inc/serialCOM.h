#ifndef SERIALCOM_H
#define SERIALCOM_H
/* 建议添加一些其他的宏简化它 */
#include <windows.h>
#include <stdint.h>

#define SERIALCOM_BUFFER_LEN	200
#define CHECK_ERROR(success, str) \
    if (!(success)) { \
        printf("错误: %s (错误码: %d)\n", str, GetLastError()); \
        return -5; \
    }


class SerialCOM
{
public:
	~SerialCOM();
	bool createCOM(const char* Ipname);
	void readCOM(DWORD len, int Start = 0);
	void writeCOM(uint8_t* sendData, DWORD len);

	DWORD bytesRead;
	DWORD bytesWritten;
	uint8_t buffer[SERIALCOM_BUFFER_LEN];

	HANDLE hcom;
private:
	bool isSerialConnected;
	bool hsuccess;

	DCB SerialInfo;
	COMMTIMEOUTS timeouts;
	unsigned long NumOfRead;		// 实际读取的字节数
};


#endif
