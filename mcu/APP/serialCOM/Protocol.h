#ifndef PROTOCOL_H
#define PROTOCOL_H

#include "Frame128_t.h"


extern Frame128_t g_data_frame;


void Protocol_Init(void);

void SendStartSignal(void);

void PictureSending(const uint8_t* p, uint32_t len);

void SendPictureStart(void);

void SendPictureEnd(void);

void Frame128ToBufferPicture(const uint8_t* p, uint8_t len, uint8_t sequence);

#endif
