#include "bmpreader.h"
#include "color.h"
#include "image.h"
#include "exceptions.h"
#include <fstream>
#include <cstdint>
#include <cmath>
#include <string>
#include <iostream>

namespace {
constexpr uint16_t FileHeaderType = 0x4D42;
constexpr uint32_t InfoHeaderSize = 40;
constexpr uint32_t InfoHeaderBitCount = 24;
constexpr float PixelSize = 255.0f;
constexpr uint32_t KMaxDimension = 16384;
}  // namespace

std::pair<Image, BMPHeaders> BMPReader::Read(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw BMPException("Не удалось открыть файл: " + filename);
    }

    BMPHeaders headers;

    file.read(reinterpret_cast<char*>(&headers.GetFileHeader()), sizeof(BMPFileHeader));
    if (!file) {
        throw BMPException("Ошибка чтения заголовка файла");
    }

    if (headers.GetFileHeader().bfType != FileHeaderType) {
        throw BMPException("Неверный формат файла");
    }

    file.read(reinterpret_cast<char*>(&headers.GetInfoHeader()), sizeof(BMPInfoHeader));
    if (!file) {
        throw BMPException("Ошибка чтения информационного заголовка");
    }

    const auto& info = headers.GetInfoHeader();

    if (info.biSize != InfoHeaderSize) {
        throw BMPException("Заголовок файла должен быть BITMAPINFOHEADER");
    }
    if (info.biPlanes != 1) {
        throw BMPException("Некорректное количество плоскостей: ожидается 1");
    }
    if (info.biBitCount != InfoHeaderBitCount) {
        throw BMPException("Поддерживаются только 24-битные изображения");
    }
    if (info.biCompression != 0) {
        throw BMPException("Сжатые изображения не поддерживаются");
    }
    if (info.biWidth <= 0) {
        throw BMPException("Некорректная ширина изображения (должна быть > 0)");
    }
    if (info.biHeight == 0) {
        throw BMPException("Некорректная высота изображения (не может быть 0)");
    }
    if (info.biHeight == std::numeric_limits<int32_t>::min()) {
        throw BMPException("Некорректное значение высоты (INT32_MIN)");
    }

    bool top_to_bottom = (info.biHeight < 0);
    uint32_t height = static_cast<uint32_t>(std::abs(info.biHeight));
    uint32_t width = static_cast<uint32_t>(info.biWidth);

    if (width > KMaxDimension || height > KMaxDimension) {
        throw BMPException("Размеры изображения превышают допустимый лимит");
    }

    if (constexpr uint32_t HeaderSize = sizeof(BMPFileHeader) + sizeof(BMPInfoHeader);
        headers.GetFileHeader().bfOffBits < HeaderSize) {
        throw BMPException("Некорректное смещение до пиксельных данных");
    }

    Image image(width, height);

    uint32_t row_size = (width * 3 + 3) & ~3;
    file.seekg(headers.GetFileHeader().bfOffBits, std::ios::beg);

    std::vector<uint8_t> buffer(row_size);
    for (uint32_t y = 0; y < height; ++y) {
        uint32_t image_row = top_to_bottom ? y : (height - 1 - y);
        file.read(reinterpret_cast<char*>(buffer.data()), row_size);
        if (!file) {
            throw BMPException("Ошибка при чтении пикселей");
        }

        for (uint32_t x = 0; x < width; ++x) {
            float b = buffer[x * 3];
            float g = buffer[x * 3 + 1];
            float r = buffer[x * 3 + 2];
            Color color(r / PixelSize, g / PixelSize, b / PixelSize);
            image.SetPixel(x, image_row, color);
        }
    }

    return {std::move(image), std::move(headers)};
}