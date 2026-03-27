#pragma once
#include <string>
#include "image.h"
#include "bmp_headers.h"
class BMPWriter {
public:
    static void Write(const std::string& filename, const Image& image, const BMPHeaders& headers);
};