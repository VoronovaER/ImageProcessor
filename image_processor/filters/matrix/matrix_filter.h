#pragma once

#include "../filter.h"
#include <vector>

class MatrixFilter : public Filter {
public:
    Image Apply(Image image) const override;
    static Image Convolve(const Image& image, const std::vector<std::vector<float>>& kernel);

protected:
    virtual std::vector<std::vector<float>> GetKernel() const = 0;
};