#pragma once
#include <cstdint>

static_assert(true);
#pragma pack(push, 1)
struct BMPFileHeader {
    uint16_t bfType;
    uint32_t bfSize;
    uint16_t bfReserved1;
    uint16_t bfReserved2;
    uint32_t bfOffBits;
};

struct BMPInfoHeader {
    uint32_t biSize;
    int32_t biWidth;
    int32_t biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t biXPelsPerMeter;
    int32_t biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
};
#pragma pack(pop)

class BMPHeaders {
public:
    BMPHeaders();
    void SetDimensions(uint32_t width, uint32_t height);

    const BMPFileHeader& GetFileHeader() const {
        return file_header_;
    }
    const BMPInfoHeader& GetInfoHeader() const {
        return info_header_;
    }

    BMPFileHeader& GetFileHeader() {
        return file_header_;
    }
    BMPInfoHeader& GetInfoHeader() {
        return info_header_;
    }

    void SetFileHeader(const BMPFileHeader& header) {
        file_header_ = header;
    }
    void SetInfoHeader(const BMPInfoHeader& header) {
        info_header_ = header;
    }

private:
    BMPFileHeader file_header_ = {};
    BMPInfoHeader info_header_ = {};
};
