#pragma once
#include "../filter.h"
#include "pixel_filter.h"

#include <memory>
#include <vector>
class GrayscaleFilter : public PixelFilter {
public:
    GrayscaleFilter();
    static std::unique_ptr<Filter> Create(const std::vector<std::string>& params);
    Color TransformPixel(const Color& c) const override;
};