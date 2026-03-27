#include "pixel_filter.h"

Image PixelFilter::Apply(Image image) const {
    const size_t width = image.GetWidth();
    const size_t height = image.GetHeight();
    Image result(width, height);
    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            const Color color = image.GetPixel(x, y);
            result.SetPixel(x, y, TransformPixel(color));
        }
    }
    return result;
}