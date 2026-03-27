#include "edge_detection_filter.h"
#include "../../exceptions.h"
#include "../pixel/grayscale_filter.h"
#include "matrix_filter.h"

namespace {
constexpr float Three = 3.0f;
}

EdgeDetectionFilter::EdgeDetectionFilter(float threshold) : threshold_(threshold) {
}

std::unique_ptr<Filter> EdgeDetectionFilter::Create(const std::vector<std::string>& params) {
    if (params.size() != 1) {
        throw FilterException("Для фильтра Edge Detection требуется один параметр");
    }
    try {
        float threshold = std::stof(params[0]);
        if (threshold < 0.0f) {
            throw FilterException("threshold должен быть положительным");
        }
        return std::make_unique<EdgeDetectionFilter>(threshold);
    } catch (const std::invalid_argument&) {
        throw FilterException("Неверный формат аргументов (ожидается float");
    } catch (const std::out_of_range&) {
        throw FilterException("Аргументы слишком большие");
    }
}
Image EdgeDetectionFilter::Apply(Image image) const {
    const GrayscaleFilter grayscale;
    image = grayscale.Apply(std::move(image));
    const std::vector<std::vector<float>> kernel = {{0, -1, 0}, {-1, 4, -1}, {0, -1, 0}};
    const Image convolved = MatrixFilter::Convolve(image, kernel);
    const size_t width = image.GetWidth();
    const size_t height = image.GetHeight();
    Image result(width, height);
    for (size_t y = 0; y < height; ++y) {
        for (size_t x = 0; x < width; ++x) {
            const Color& c = convolved.GetPixel(x, y);
            float value = (c.r_ + c.g_ + c.b_) / Three;
            if (value > threshold_) {
                result.SetPixel(x, y, Color(1.0f, 1.0f, 1.0f));
            } else {
                result.SetPixel(x, y, Color(0.0f, 0.0f, 0.0f));
            }
        }
    }
    return result;
}