#include "image.h"
#include <stdexcept>

Image::Image(size_t width, size_t height) : width_(width), height_(height), pixels_(width * height) {
}

size_t Image::GetWidth() const noexcept {
    return width_;
}
size_t Image::GetHeight() const noexcept {
    return height_;
}

const Color& Image::GetPixel(size_t x, size_t y) const {
    if (x >= width_ || y >= height_) {
        throw std::out_of_range("Координаты пикселя за пределами изображения");
    }
    return pixels_[y * width_ + x];
}

void Image::SetPixel(size_t x, size_t y, const Color& color) {
    if (x >= width_ || y >= height_) {
        throw std::out_of_range("Координаты пикселя за пределами изображения");
    }
    pixels_[y * width_ + x] = color;
}

const std::vector<Color>& Image::GetData() const noexcept {
    return pixels_;
}
std::vector<Color>& Image::GetData() noexcept {
    return pixels_;
}