#pragma once
#include "../filter.h"

#include <memory>
#include <vector>
class EdgeDetectionFilter : public Filter {
public:
    explicit EdgeDetectionFilter(float threshold);
    static std::unique_ptr<Filter> Create(const std::vector<std::string>& params);
    Image Apply(Image image) const override;

private:
    float threshold_;
};