#pragma once
#include "../filter.h"
#include "pixel_filter.h"

#include <memory>
#include <vector>
class NegativeFilter : public PixelFilter {
public:
    NegativeFilter();
    static std::unique_ptr<Filter> Create(const std::vector<std::string>& params);
    Color TransformPixel(const Color& c) const override;
};