#include "ppm_io.h"
#include <vector>
#include <cstring>
#include <cassert>
#include <iostream>

static void skip_ws_and_comments(FILE *f) {
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (c == '#') {
            while ((c = fgetc(f)) != EOF && c != '\n');
        } else if (isspace(c)) {
            continue;
        } else {
            ungetc(c, f);
            break;
        }
    }
}

bool read_ppm_rgb(const std::string &path, int &w, int &h, RGB **img) {
    *img = nullptr;
    FILE *f = fopen(path.c_str(), "rb");
    if (!f) return false;
    char magic[3] = {0};
    if (fread(magic, 1, 2, f) != 2) { fclose(f); return false; }
    if (strncmp(magic, "P6", 2) != 0) { fclose(f); return false; }
    skip_ws_and_comments(f);
    if (fscanf(f, "%d", &w) != 1) { fclose(f); return false; }
    skip_ws_and_comments(f);
    if (fscanf(f, "%d", &h) != 1) { fclose(f); return false; }
    skip_ws_and_comments(f);
    int maxv;
    if (fscanf(f, "%d", &maxv) != 1 || maxv != 255) { fclose(f); return false; }
    fgetc(f);
    size_t n = (size_t)w * h;
    std::vector<uint8_t> raw(n*3);
    if (fread(raw.data(), 1, n*3, f) != n*3) { fclose(f); return false; }
    fclose(f);
    *img = (RGB*)malloc(n * sizeof(RGB));
    for (size_t i = 0; i < n; ++i) {
        (*img)[i].r = raw[i*3+0];
        (*img)[i].g = raw[i*3+1];
        (*img)[i].b = raw[i*3+2];
    }
    return true;
}

bool write_pgm_p5(const std::string &path, int w, int h, const u8 *gray) {
    FILE *f = fopen(path.c_str(), "wb");
    if (!f) return false;
    fprintf(f, "P5\n%d %d\n255\n", w, h);
    size_t n = (size_t)w*h;
    if (fwrite(gray, 1, n, f) != n) { fclose(f); return false; }
    fclose(f);
    return true;
}

bool write_ppm_p6_gray3(const std::string &path, int w, int h, const u8 *gray) {
    FILE *f = fopen(path.c_str(), "wb");
    if (!f) return false;
    fprintf(f, "P6\n%d %d\n255\n", w, h);
    size_t n = (size_t)w*h;
    for (size_t i = 0; i < n; ++i) {
        uint8_t v = gray[i];
        fputc(v, f); fputc(v, f); fputc(v, f);
    }
    fclose(f);
    return true;
}
