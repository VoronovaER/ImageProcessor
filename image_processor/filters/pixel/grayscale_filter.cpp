#include "grayscale_filter.h"
#include "../../exceptions.h"

GrayscaleFilter::GrayscaleFilter() = default;

std::unique_ptr<Filter> GrayscaleFilter::Create(const std::vector<std::string>& params) {
    if (!params.empty()) {
        throw FilterException("Фильтр Grayscale не принимает параметров");
    }
    return std::make_unique<GrayscaleFilter>();
}
Color GrayscaleFilter::TransformPixel(const Color& c) const {
    const float new_color = 0.299f * c.r_ + 0.587f * c.g_ + 0.114f * c.b_;
    return Color(new_color, new_color, new_color);
}
