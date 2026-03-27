#include "bmp_headers.h"
#include <cstring>

namespace {

constexpr uint16_t KBm = 0x4D42;
constexpr uint32_t KInfoHeaderSize = 40;
constexpr uint16_t KBitCount24 = 24;

}  // namespace

BMPHeaders::BMPHeaders() {
    std::memset(&file_header_, 0, sizeof(file_header_));
    std::memset(&info_header_, 0, sizeof(info_header_));

    file_header_.bfType = KBm;
    info_header_.biSize = KInfoHeaderSize;
    info_header_.biPlanes = 1;
    info_header_.biBitCount = KBitCount24;
    info_header_.biCompression = 0;
}

void BMPHeaders::SetDimensions(uint32_t width, uint32_t height) {
    info_header_.biWidth = static_cast<int32_t>(width);
    info_header_.biHeight = static_cast<int32_t>(height);

    const uint32_t row_size = (width * 3 + 3) & ~3;
    info_header_.biSizeImage = row_size * height;

    const uint32_t header_size = static_cast<uint32_t>(sizeof(BMPFileHeader) + sizeof(BMPInfoHeader));
    file_header_.bfOffBits = header_size;
    file_header_.bfSize = header_size + info_header_.biSizeImage;
}