#ifndef IMGDECODE_H
#define IMGDECODE_H

#include <opencv2/opencv.hpp>
#include <vector>
#include <stdint.h>


/*
* @brief 从串口数据流中解析图片，失败返回空图片，成功则输出正确的图片。
*/
cv::Mat decodeImgFromBuffer(const std::vector<uint8_t>& buffer);


#endif
