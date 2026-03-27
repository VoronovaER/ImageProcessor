#pragma once
#include <vector>
#include "color.h"

class Image {
public:
    Image(size_t width, size_t height);
    size_t GetWidth() const noexcept;
    size_t GetHeight() const noexcept;

    const Color& GetPixel(size_t x, size_t y) const;
    void SetPixel(size_t x, size_t y, const Color& color);

    const std::vector<Color>& GetData() const noexcept;
    std::vector<Color>& GetData() noexcept;

private:
    size_t width_;
    size_t height_;
    std::vector<Color> pixels_;
};