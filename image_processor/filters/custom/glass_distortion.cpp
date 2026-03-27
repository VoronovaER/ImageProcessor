#include "glass_distortion.h"
#include "../../exceptions.h"
#include <cmath>
#include <algorithm>
#include "../../bmpreader.h"

namespace {
constexpr float Three = 3.0f;
}

GlassDistortionFilter::GlassDistortionFilter(float scale, Image texture) : scale_(scale), texture_(std::move(texture)) {
    size_t tw = texture_.GetWidth();
    size_t th = texture_.GetHeight();
    float sum = 0.0f;
    for (size_t y = 0; y < th; ++y) {
        for (size_t x = 0; x < tw; ++x) {
            const Color& c = texture_.GetPixel(x, y);
            sum += (c.r_ + c.g_ + c.b_) / Three;
        }
    }
    avg_intensity_ = sum / static_cast<float>(tw * th);
}

Image GlassDistortionFilter::Apply(Image image) const {
    const size_t w = image.GetWidth();
    const size_t h = image.GetHeight();
    const size_t tw = texture_.GetWidth();
    const size_t th = texture_.GetHeight();

    Image result(w, h);
    for (size_t y = 0; y < h; ++y) {
        for (size_t x = 0; x < w; ++x) {
            size_t tx = static_cast<size_t>(static_cast<float>(x) / static_cast<float>(w) * static_cast<float>(tw));
            size_t ty = static_cast<size_t>(static_cast<float>(y) / static_cast<float>(h) * static_cast<float>(th));
            tx = std::min(tx, tw - 1);
            ty = std::min(ty, th - 1);

            const Color& tex_color = texture_.GetPixel(tx, ty);
            const float intensity = (tex_color.r_ + tex_color.g_ + tex_color.b_) / 3.0f;
            float dx = (intensity - avg_intensity_) * scale_;
            float dy = (intensity - avg_intensity_) * scale_;

            int nx = static_cast<int>(x) + static_cast<int>(dx);
            int ny = static_cast<int>(y) + static_cast<int>(dy);
            nx = std::clamp(nx, 0, static_cast<int>(w) - 1);
            ny = std::clamp(ny, 0, static_cast<int>(h) - 1);

            result.SetPixel(x, y, image.GetPixel(nx, ny));
        }
    }
    return result;
}

std::unique_ptr<Filter> GlassDistortionFilter::Create(const std::vector<std::string>& params) {
    if (params.size() != 2) {
        throw FilterException("Для фильтра Glass Distortion требуются scale и texture (BMP файл)");
    }
    try {
        float scale = std::stof(params[0]);
        if (scale <= 0.0f) {
            throw FilterException("scale должен быть положительным");
        }
        std::string filename = params[1];
        Image texture = BMPReader::Read(filename).first;
        return std::make_unique<GlassDistortionFilter>(scale, texture);
    } catch (const BMPException& e) {
        throw FilterException("Ошибка в имени файла texture: " + static_cast<std::string>(e.what()));
    } catch (const std::invalid_argument&) {
        throw FilterException("Неверный формат аргументов (ожидается float");
    } catch (const std::out_of_range&) {
        throw FilterException("Аргументы слишком большие");
    }
}