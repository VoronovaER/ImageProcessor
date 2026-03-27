#pragma once
#include "bmp_headers.h"

#include "image.h"
#include <string>

class BMPReader {
public:
    static std::pair<Image, BMPHeaders> Read(const std::string& filename);
};