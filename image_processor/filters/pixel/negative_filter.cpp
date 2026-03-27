#include "negative_filter.h"
#include "../../exceptions.h"

NegativeFilter::NegativeFilter() = default;

std::unique_ptr<Filter> NegativeFilter::Create(const std::vector<std::string>& params) {
    if (!params.empty()) {
        throw FilterException("Фильтр Negative не принимает параметров");
    }
    return std::make_unique<NegativeFilter>();
}
Color NegativeFilter::TransformPixel(const Color& c) const {
    return Color(1 - c.r_, 1 - c.g_, 1 - c.b_);
}