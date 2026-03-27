#pragma once
#include "../filter.h"
#include "matrix_filter.h"

#include <memory>
#include <vector>
class SharpeningFilter : public MatrixFilter {
public:
    SharpeningFilter();
    static std::unique_ptr<Filter> Create(const std::vector<std::string>& params);
    std::vector<std::vector<float>> GetKernel() const override;
};