#pragma once
#include "../filter.h"
#include <memory>

class BlurBox : public Filter {
public:
    explicit BlurBox(size_t range);
    static std::unique_ptr<Filter> Create(const std::vector<std::string>& params);
    Image Apply(Image image) const override;

private:
    size_t range_ = 0;
};
