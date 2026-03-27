#include "matrix_filter.h"
#include <algorithm>
#include <cmath>

Image MatrixFilter::Convolve(const Image& image, const std::vector<std::vector<float>>& kernel) {
    const size_t width = image.GetWidth();
    const size_t height = image.GetHeight();

    Image result(width, height);
    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            float r = 0.0f;
            float g = 0.0f;
            float b = 0.0f;
            for (int ky = -1; ky <= 1; ++ky) {
                for (int kx = -1; kx <= 1; ++kx) {
                    const int src_x = std::clamp(static_cast<int>(x) + kx, 0, static_cast<int>(width) - 1);
                    const int src_y = std::clamp(static_cast<int>(y) + ky, 0, static_cast<int>(height) - 1);
                    const Color& c = image.GetPixel(static_cast<size_t>(src_x), static_cast<size_t>(src_y));
                    float k = kernel[ky + 1][kx + 1];
                    r += k * c.r_;
                    g += k * c.g_;
                    b += k * c.b_;
                }
            }
            r = std::clamp(r, 0.0f, 1.0f);
            g = std::clamp(g, 0.0f, 1.0f);
            b = std::clamp(b, 0.0f, 1.0f);
            result.SetPixel(x, y, Color(r, g, b));
        }
    }
    return result;
}

Image MatrixFilter::Apply(const Image image) const {
    return Convolve(image, GetKernel());
}