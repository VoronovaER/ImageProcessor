#include "sharpening_filter.h"
#include "../../exceptions.h"

namespace {
constexpr int Five = 5;
}

SharpeningFilter::SharpeningFilter() = default;

std::unique_ptr<Filter> SharpeningFilter::Create(const std::vector<std::string>& params) {
    if (!params.empty()) {
        throw FilterException("Фильтр Sharpening не принимает параметров");
    }
    return std::make_unique<SharpeningFilter>();
}
std::vector<std::vector<float>> SharpeningFilter::GetKernel() const {
    return {{0, -1, 0}, {-1, Five, -1}, {0, -1, 0}};
}