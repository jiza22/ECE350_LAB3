#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include "sobel.h"
#include "ppm_io.h"

int main(int argc, char **argv) {
    const char *in_path  = (argc > 1) ? argv[1] : "lena_512.ppm";
    const char *out_pgm  = (argc > 2) ? argv[2] : "sobel_out.pgm";
    const char *out_ppm  = (argc > 3) ? argv[3] : "sobel_out.ppm";

    int w, h;
    RGB *img = nullptr;
    if (!read_ppm_rgb(in_path, w, h, &img)) {
        std::cerr << "Failed to read input PPM: " << in_path << std::endl;
        return 1;
    }
    if (w != IMG_W || h != IMG_H) {
        std::cerr << "Image size mismatch. Expected " << IMG_W << "x" << IMG_H
                  << ", got " << w << "x" << h << std::endl;
        free(img);
        return 2;
    }

    static RGB in_img[IMG_H][IMG_W];
    static u8  out_img[IMG_H][IMG_W];
#pragma HLS ARRAY_PARTITION variable=in_img complete dim=2
#pragma HLS ARRAY_PARTITION variable=out_img complete dim=2

    for (int y = 0; y < IMG_H; y++) {
        for (int x = 0; x < IMG_W; x++) {
            in_img[y][x] = img[y*IMG_W + x];
        }
    }
    free(img);

    sobel_accel(in_img, out_img);

    std::vector<u8> gray(IMG_W*IMG_H);
    for (int y = 0; y < IMG_H; y++) {
        for (int x = 0; x < IMG_W; x++) {
            gray[y*IMG_W + x] = out_img[y][x];
        }
    }

    if (!write_pgm_p5(out_pgm, IMG_W, IMG_H, gray.data())) {
        std::cerr << "Failed to write " << out_pgm << std::endl;
        return 3;
    }
    if (!write_ppm_p6_gray3(out_ppm, IMG_W, IMG_H, gray.data())) {
        std::cerr << "Failed to write " << out_ppm << std::endl;
        return 4;
    }

    std::cout << "C-sim OK. Wrote: " << out_pgm << " and " << out_ppm << std::endl;
    return 0;
}
