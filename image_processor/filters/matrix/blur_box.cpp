#include "blur_box.h"
#include <algorithm>
#include "exceptions.h"
#include <iostream>

BlurBox::BlurBox(const size_t range) : range_(range) {
}

std::unique_ptr<Filter> BlurBox::Create(const std::vector<std::string>& params) {
    if (params.size() != 1) {
        throw FilterException("Для фильтра BlurBox требуется range");
    }
    int range = std::stoi(params[0]);
    if (range <= 0.0f) {
        throw FilterException("scale должен быть положительным");
    }
    size_t new_range = static_cast<size_t>(range);
    return std::make_unique<BlurBox>(new_range);
}

Image BlurBox::Apply(Image image) const {
    const size_t width = image.GetWidth();
    const size_t height = image.GetHeight();
    const size_t new_range = std::min(std::min(width, range_), height);

    Image result(width, height);
    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            float r = 0.0f;
            float g = 0.0f;
            float b = 0.0f;
            float ca = 0;
            for (int ky = -new_range; ky <= static_cast<int>(new_range); ++ky) {
                for (int kx = -new_range; kx <= static_cast<int>(new_range); ++kx) {
                    const int src_x = std::clamp(static_cast<int>(x) + kx, 0, static_cast<int>(width) - 1);
                    const int src_y = std::clamp(static_cast<int>(y) + ky, 0, static_cast<int>(height) - 1);
                    const Color& c = image.GetPixel(static_cast<size_t>(src_x), static_cast<size_t>(src_y));
                    r += c.r_;
                    g += c.g_;
                    b += c.b_;
                    ca += 1;
                }
            }
            result.SetPixel(x, y, Color(r / (ca), g / (ca), b / (ca)));
        }
    }
    return result;
}