#include "crop_filter.h"
#include "../exceptions.h"

CropFilter::CropFilter(size_t width, size_t height) : width_(width), height_(height) {
}
std::unique_ptr<Filter> CropFilter::Create(const std::vector<std::string>& params) {
    if (params.size() != 2) {
        throw FilterException("Для фильтра Crop нужно 2 параметра");
    }
    try {
        const ino64_t width = std::stoll(params[0]);
        const int64_t height = std::stoll(params[1]);
        if (width <= 0 || height <= 0) {
            throw FilterException("Ширина и высота должны быть положительными числами");
        }
        return std::make_unique<CropFilter>(static_cast<size_t>(width), static_cast<size_t>(height));
    } catch (const std::invalid_argument&) {
        throw FilterException("Неверный формат аргументов (ожидается float");
    } catch (const std::out_of_range&) {
        throw FilterException("Аргументы слишком большие");
    }
}
Image CropFilter::Apply(const Image image) const {
    const size_t new_width = std::min(width_, image.GetWidth());
    const size_t new_height = std::min(height_, image.GetHeight());
    Image result(new_width, new_height);
    for (size_t y = 0; y < new_height; ++y) {
        for (size_t x = 0; x < new_width; ++x) {
            result.SetPixel(x, y, image.GetPixel(x, y));
        }
    }
    return result;
}