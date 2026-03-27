#include "gaussian_blur_filter.h"
#include "../exceptions.h"
#include <cmath>
#include <algorithm>

namespace {
constexpr float Coeff2 = 2.0f;
constexpr float Coeff3 = 3.0f;
}  // namespace

GaussianBlurFilter::GaussianBlurFilter(float sigma) : sigma_(sigma) {
    ComputeKernel();
}

void GaussianBlurFilter::ComputeKernel() {
    if (sigma_ <= 0.0f) {
        throw FilterException("Сигма должна быть положительна");
    }
    radius_ = static_cast<int>(std::ceil(Coeff3 * sigma_));
    int size = 2 * radius_ + 1;
    kernel_.resize(size);

    float sum = 0.0f;
    for (int i = -radius_; i <= radius_; ++i) {
        float x = static_cast<float>(i);
        float val = std::exp(-(x * x) / (Coeff2 * sigma_ * sigma_));
        kernel_[i + radius_] = val;
        sum += val;
    }
    for (float& v : kernel_) {
        v /= sum;
    }
}

Image GaussianBlurFilter::BlurHorizontal(const Image& image) const {
    const size_t width = image.GetWidth();
    const size_t height = image.GetHeight();
    Image result(width, height);

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            float r = 0.0f;
            float g = 0.0f;
            float b = 0.0f;
            for (int i = -radius_; i <= radius_; ++i) {
                int nx = static_cast<int>(x) + i;
                nx = std::clamp(nx, 0, static_cast<int>(width) - 1);
                const Color& c = image.GetPixel(static_cast<size_t>(nx), y);
                float w = kernel_[i + radius_];
                r += w * c.r_;
                g += w * c.g_;
                b += w * c.b_;
            }
            result.SetPixel(x, y, Color(r, g, b));
        }
    }
    return result;
}

Image GaussianBlurFilter::BlurVertical(const Image& image) const {
    const size_t width = image.GetWidth();
    const size_t height = image.GetHeight();
    Image result(width, height);

    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            float r = 0.0f;
            float g = 0.0f;
            float b = 0.0f;
            for (int i = -radius_; i <= radius_; ++i) {
                int ny = static_cast<int>(y) + i;
                ny = std::clamp(ny, 0, static_cast<int>(height) - 1);
                const Color& c = image.GetPixel(x, static_cast<size_t>(ny));
                float w = kernel_[i + radius_];
                r += w * c.r_;
                g += w * c.g_;
                b += w * c.b_;
            }
            result.SetPixel(x, y, Color(r, g, b));
        }
    }
    return result;
}

Image GaussianBlurFilter::Apply(Image image) const {
    image = BlurHorizontal(image);
    image = BlurVertical(image);
    return image;
}

std::unique_ptr<Filter> GaussianBlurFilter::Create(const std::vector<std::string>& params) {
    if (params.size() != 1) {
        throw FilterException("Для фильтра Gaussian Blur требуется один параметр");
    }
    try {
        float sigma = std::stof(params[0]);
        if (sigma <= 0.0f) {
            throw FilterException("Sigma must be positive");
        }
        return std::make_unique<GaussianBlurFilter>(sigma);
    } catch (const std::invalid_argument&) {
        throw FilterException("Неверный формат аргументов (ожидается float");
    } catch (const std::out_of_range&) {
        throw FilterException("Аргументы слишком большие");
    }
}