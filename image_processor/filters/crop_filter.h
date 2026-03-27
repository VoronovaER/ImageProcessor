#pragma once
#include "filter.h"
#include <memory>
#include <vector>
class CropFilter : public Filter {
public:
    CropFilter(size_t width, size_t height);
    static std::unique_ptr<Filter> Create(const std::vector<std::string>& params);
    Image Apply(Image image) const override;

private:
    size_t width_;
    size_t height_;
};