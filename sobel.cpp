#include "sobel.h"
#include <hls_math.h>


static u8 rgb2gray(const RGB &p) {
#pragma HLS INLINE
    ap_uint<16> y = 77*p.r + 150*p.g + 29*p.b;
    return (u8)(y >> 8);
}

void sobel_accel(const RGB in_img[IMG_H][IMG_W], u8 out_img[IMG_H][IMG_W]) {
#pragma HLS INTERFACE ap_memory port=in_img
#pragma HLS INTERFACE ap_memory port=out_img
#pragma HLS ARRAY_PARTITION variable=in_img complete dim=2
#pragma HLS ARRAY_PARTITION variable=out_img complete dim=2
#pragma HLS INLINE off

    u8 linebuf[3][IMG_W];
#pragma HLS ARRAY_PARTITION variable=linebuf complete dim=1

    row_init:
    for (int x = 0; x < IMG_W; x++) {
#pragma HLS PIPELINE II=1
        linebuf[0][x] = rgb2gray(in_img[0][x]);
        linebuf[1][x] = rgb2gray(in_img[1][x]);
    }

    for (int x = 0; x < IMG_W; x++) {
#pragma HLS PIPELINE II=1
        out_img[0][x] = 0;
        out_img[IMG_H-1][x] = 0;
    }
    for (int y = 1; y < IMG_H-1; y++) {
#pragma HLS PIPELINE II=1
        out_img[y][0] = 0;
        out_img[y][IMG_W-1] = 0;
    }

    main_rows:
    for (int y = 1; y < IMG_H-1; y++) {
        read_row:
        for (int x = 0; x < IMG_W; x++) {
#pragma HLS PIPELINE II=1
            linebuf[2][x] = rgb2gray(in_img[y+1][x]);
        }

        compute_cols:
        for (int x = 1; x < IMG_W-1; x++) {
#pragma HLS PIPELINE II=1

            u8 p00 = linebuf[0][x-1], p01 = linebuf[0][x], p02 = linebuf[0][x+1];
            u8 p10 = linebuf[1][x-1], p11 = linebuf[1][x], p12 = linebuf[1][x+1];
            u8 p20 = linebuf[2][x-1], p21 = linebuf[2][x], p22 = linebuf[2][x+1];

            int gx = -p00 + p02 - (p10<<1) + (p12<<1) - p20 + p22;
            int gy =  p00 + (p01<<1) + p02 - p20 - (p21<<1) - p22;

            int agx = gx < 0 ? -gx : gx;
            int agy = gy < 0 ? -gy : gy;
            int mag = agx + agy;

            if (mag > 255) mag = 255;
            out_img[y][x] = (u8)mag;
        }

        for (int x = 0; x < IMG_W; x++) {
#pragma HLS PIPELINE II=1
            linebuf[0][x] = linebuf[1][x];
            linebuf[1][x] = linebuf[2][x];
        }
    }
}
