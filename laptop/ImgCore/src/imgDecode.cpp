#include "imgDecode.h"

using namespace cv;

Mat decodeImgFromBuffer(const std::vector<uint8_t>& buffer)
{
	if (buffer.empty())
	{
		printf("buffer 是空的。无法解析！\n");
		return Mat();
	}
	Mat img = imdecode(buffer, IMREAD_COLOR);
	if (img.empty())
	{
		printf("解析失败，无法从当前数据中解析出图片！当前buffer长度为：%d\n", (int)buffer.size());
		/*bool isOK1 = (buffer[0] == 0xFF) && (buffer[1] == 0xD8);
		bool isOK2 = (buffer[(int)buffer.size()-2] == 0xFF) && (buffer[(int)buffer.size() - 1] == 0xD9);
		printf("当前头尾校验：%d, %d\n", (uint8_t)buffer[8], buffer[(int)buffer.size()-1]);
		printf("当前头尾校验：%d, %d\n", (int)isOK1, isOK2);*/
		for (int i = 456; i < 480; i++)
		{
			printf("%d\n", buffer[i]);
		}
		/*if (isOK1)
		{
			printf("当前头部校验成功\n");
		}
		if (isOK2)
		{
			printf("当前尾部校验成功\n");
		}*/
		return Mat();
	}
	return img;
}

