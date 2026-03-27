#pragma once

#include "../filter.h"

class PixelFilter : public Filter {
public:
    Image Apply(Image image) const final;

protected:
    virtual Color TransformPixel(const Color& c) const = 0;
};