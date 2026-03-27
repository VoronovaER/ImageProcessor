#pragma once

#include "filter.h"
#include <memory>
#include <vector>
#include <string>

class GaussianBlurFilter : public Filter {
public:
    explicit GaussianBlurFilter(float sigma);
    Image Apply(Image image) const override;
    static std::unique_ptr<Filter> Create(const std::vector<std::string>& params);

private:
    float sigma_;
    std::vector<float> kernel_;
    int radius_;

    void ComputeKernel();
    Image BlurHorizontal(const Image& image) const;
    Image BlurVertical(const Image& image) const;
};