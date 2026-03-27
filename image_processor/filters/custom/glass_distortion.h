#pragma once

#include "../filter.h"
#include <memory>
#include <vector>
#include <string>

class GlassDistortionFilter : public Filter {
public:
    explicit GlassDistortionFilter(float scale, Image texture);
    Image Apply(Image image) const override;
    static std::unique_ptr<Filter> Create(const std::vector<std::string>& params);

private:
    float scale_;
    Image texture_;
    float avg_intensity_;
};