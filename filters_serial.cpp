#include "filters_serial.h"
#include <cstring>
#include <algorithm>

void aplicar_kernel(const float kernel[3][3], unsigned char* input, unsigned char* output, int width, int height) {
    for (int y = 1; y < height - 1; ++y) {
        for (int x = 1; x < width - 1; ++x) {
            float sum[4] = {0, 0, 0, 0};
            for (int ky = -1; ky <= 1; ++ky) {
                for (int kx = -1; kx <= 1; ++kx) {
                    int idx = 4 * ((y + ky) * width + (x + kx));
                    float k = kernel[ky + 1][kx + 1];
                    for (int c = 0; c < 4; ++c) {
                        sum[c] += input[idx + c] * k;
                    }
                }
            }
            int out_idx = 4 * (y * width + x);
            for (int c = 0; c < 4; ++c) {
                output[out_idx + c] = (unsigned char) std::min(std::max(int(sum[c]), 0), 255);
            }
        }
    }
}

void aplicar_filtro_serial(unsigned char* input, unsigned char* output, int width, int height, int tipo) {
    float kernel[3][3] = {};
    switch (tipo) {
        case 1: // Laplaciano
            std::memcpy(kernel, (float[3][3]){
                {0, -1, 0},
                {-1, 4, -1},
                {0, -1, 0}}, sizeof(kernel));
            break;
        case 2: // Sobel Horizontal
            std::memcpy(kernel, (float[3][3]){
                {-1, -2, -1},
                {0, 0, 0},
                {1, 2, 1}}, sizeof(kernel));
            break;
        case 3: // Sobel Vertical
            std::memcpy(kernel, (float[3][3]){
                {-1, 0, 1},
                {-2, 0, 2},
                {-1, 0, 1}}, sizeof(kernel));
            break;
        case 4: // Blur Promedio
            std::memcpy(kernel, (float[3][3]){
                {1.0f/9, 1.0f/9, 1.0f/9},
                {1.0f/9, 1.0f/9, 1.0f/9},
                {1.0f/9, 1.0f/9, 1.0f/9}}, sizeof(kernel));
            break;
        case 5: // Blur Gaussiano
            std::memcpy(kernel, (float[3][3]){
                {1/16.0f, 2/16.0f, 1/16.0f},
                {2/16.0f, 4/16.0f, 2/16.0f},
                {1/16.0f, 2/16.0f, 1/16.0f}}, sizeof(kernel));
            break;
        case 6: // Enfocar
            std::memcpy(kernel, (float[3][3]){
                {0, -1, 0},
                {-1, 5, -1},
                {0, -1, 0}}, sizeof(kernel));
            break;
        case 7: // Relieve
            std::memcpy(kernel, (float[3][3]){
                {-2, -1, 0},
                {-1, 1, 1},
                {0, 1, 2}}, sizeof(kernel));
            break;
        default:
            return;
    }
    aplicar_kernel(kernel, input, output, width, height);
}