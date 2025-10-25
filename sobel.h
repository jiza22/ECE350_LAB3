#ifndef SOBEL_H
#define SOBEL_H

#include <ap_int.h>
#include <hls_stream.h>

typedef ap_uint<8> u8;
struct RGB { u8 r, g, b; };

const int IMG_W = 512;
const int IMG_H = 512;

void sobel_accel(const RGB in_img[IMG_H][IMG_W], u8 out_gray[IMG_H][IMG_W]);

#endif
