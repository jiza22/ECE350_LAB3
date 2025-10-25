#ifndef PPM_IO_H
#define PPM_IO_H

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <string>
#include "sobel.h"

bool read_ppm_rgb(const std::string &path, int &w, int &h, RGB **img);
bool write_pgm_p5(const std::string &path, int w, int h, const u8 *gray);
bool write_ppm_p6_gray3(const std::string &path, int w, int h, const u8 *gray);

#endif
