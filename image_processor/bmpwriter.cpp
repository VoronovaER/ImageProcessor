#include "bmpwriter.h"
#include <fstream>
#include <cstdint>
#include <vector>
#include "exceptions.h"

namespace {
constexpr float PixelSize = 255.0f;
constexpr float PaddingSize = 0.5f;
}  // namespace

void BMPWriter::Write(const std::string& filename, const Image& image, const BMPHeaders& headers) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw BMPException("Не удалось создать файл: " + filename);
    }

    uint32_t width = static_cast<uint32_t>(image.GetWidth());
    uint32_t height = static_cast<uint32_t>(image.GetHeight());

    uint32_t row_size = (width * 3 + 3) & ~3;

    BMPHeaders out_headers = headers;
    out_headers.SetDimensions(width, height);
    file.write(reinterpret_cast<const char*>(&out_headers.GetFileHeader()), sizeof(BMPFileHeader));
    file.write(reinterpret_cast<const char*>(&out_headers.GetInfoHeader()), sizeof(BMPInfoHeader));
    if (!file) {
        throw BMPException("Ошибка записи заголовков");
    }

    std::vector<uint8_t> row_buffer(row_size, 0);
    for (uint32_t y = 0; y < height; ++y) {
        std::fill(row_buffer.begin(), row_buffer.end(), 0);
        uint32_t image_row = height - 1 - y;
        const Color* row_data = &image.GetData()[image_row * width];
        for (uint32_t x = 0; x < width; ++x) {
            const Color& c = row_data[x];
            uint8_t r = static_cast<uint8_t>(c.r_ * PixelSize + PaddingSize);
            uint8_t g = static_cast<uint8_t>(c.g_ * PixelSize + PaddingSize);
            uint8_t b = static_cast<uint8_t>(c.b_ * PixelSize + PaddingSize);
            row_buffer[x * 3 + 0] = b;
            row_buffer[x * 3 + 1] = g;
            row_buffer[x * 3 + 2] = r;
        }
        file.write(reinterpret_cast<const char*>(row_buffer.data()), row_size);
        if (!file) {
            throw BMPException("Ошибка записи пикселей");
        }
    }

    file.close();
}