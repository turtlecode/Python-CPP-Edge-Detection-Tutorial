#include <vector>
#include <cmath>
#include <cstdint>

// Use extern "C" to prevent C++ name mangling
extern "C" {
    void edge_detect(const uint8_t* input, uint8_t* output, int width, int height) {
        // Sobel operator kernels
        int gx[3][3] = {
            {-1, 0, 1},
            {-2, 0, 2},
            {-1, 0, 1}
        };
        int gy[3][3] = {
            {-1, -2, -1},
            { 0,  0,  0},
            { 1,  2,  1}
        };

        // Iterate through all pixels except borders
        for (int y = 1; y < height - 1; ++y) {
            for (int x = 1; x < width - 1; ++x) {
                int sumX = 0;
                int sumY = 0;

                // Apply Sobel filter
                for (int ky = -1; ky <= 1; ++ky) {
                    for (int kx = -1; kx <= 1; ++kx) {
                        int pixel = input[(y + ky) * width + (x + kx)];
                        sumX += gx[ky + 1][kx + 1] * pixel;
                        sumY += gy[ky + 1][kx + 1] * pixel;
                    }
                }

                // Compute gradient magnitude
                int magnitude = std::sqrt(sumX * sumX + sumY * sumY);
                output[y * width + x] = (uint8_t)std::min(255, magnitude);
            }
        }
    }
}
