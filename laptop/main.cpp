#include <iostream>
#include "serialCOM.h"
#include "Protocol.h"
#include "imgDecode.h"


int main()
{
	Serial128 comm;
	int mycmd;
	bool isReceivingPicture = true;
	cv::Mat img;
	char cmdtext[100] = "hello,world, hello,world";

	/*uint8_t c = 123;
	printf("%c", c);*/

	/*uint32_t i = 24 + DATA_LENGTH + DATA_LENGTH;
	uint8_t index = 12;
	printf("%d\n", (uint8_t)0xFF);*/

	printf("正在初始化串口，请稍等！\n");
	
	if (comm.Init("COM4") == false)
	{
		printf("串口初始化失败，请重试或等待串口打开！\n");
		return -1;
	}

	printf("串口配置完成，可以进行收发信息！\n");

	bool ans = comm.WaitForStart();
	if (ans != true)
	{
		printf("初始化失败，请重启所有设备！\n");
		return -1;
	}
	printf("初始化成功！\n");

	while (isReceivingPicture)
	{
		printf("请输入你的指令\n0：接受图片；1：发送指令\n请输入你的指令：");
		scanf("%d", &mycmd);

		if(mycmd == 0)
		{
			printf("等待发送指令 ... \n");
			comm.CmdAnalyze();

			img = decodeImgFromBuffer(comm.imgBuffer);

			if (!img.empty())
			{
				imshow("Image", img);
				cv::imwrite("img.jpg", img);
				isReceivingPicture = false;
			}
		}
		else if (mycmd == 1)
		{
			comm.CmdSending(0x00, (uint8_t*)cmdtext, (uint8_t)13);		// strlen(cmdtext)
		}
		// reinterpret_cast<uint8_t*>(cmdtext);
	}
	cv::waitKey(0);

	return 0;
}




