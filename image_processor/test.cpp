#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "bmp_headers.h"
#include "bmpreader.h"
#include "bmpwriter.h"
#include "exceptions.h"
#include "image.h"

#include "argument_parser.h"
#include "filters/crop_filter.h"
#include "filters/custom/glass_distortion.h"
#include "filters/gaussian_blur_filter.h"
#include "filters/matrix/edge_detection_filter.h"
#include "filters/matrix/sharpening_filter.h"
#include "filters/pixel/grayscale_filter.h"
#include "filters/pixel/negative_filter.h"

#include <cstdio>
#include <random>

namespace {
constexpr size_t KTestWidth = 5;
constexpr size_t KTestHeight = 5;
constexpr size_t KSmallSize = 2;
constexpr size_t KTinySize = 1;
constexpr float KRed = 1.0f;
constexpr float KZero = 0.0f;
constexpr float KHalf = 0.5f;
constexpr float KPoint2 = 0.2f;
constexpr float KPoint5 = 0.5f;
constexpr float KPoint8 = 0.8f;
constexpr float KEpsilon = 0.01f;
constexpr float KPreciseEpsilon = 1e-5f;
constexpr float KLuminanceRed = 0.299f;
constexpr float KLuminanceGreen = 0.587f;
constexpr float KLuminanceBlue = 0.114f;
constexpr float KEdgeThreshold = 0.5f;
constexpr float KBlurSigma = 1.0f;
constexpr float KGlassScale = 5.0f;
constexpr int KRandomSeed = 42;
constexpr int KCropWidth = 3;
constexpr int KCropHeight = 2;
constexpr int KTextureSize = 4;
constexpr int Argc = 7;
}  // namespace

Image RandomImage(size_t w, size_t h) {
    static std::mt19937 rng(KRandomSeed);
    std::uniform_real_distribution<float> dist(KZero, KRed);
    Image img(w, h);
    for (size_t y = 0; y < h; ++y) {
        for (size_t x = 0; x < w; ++x) {
            img.SetPixel(x, y, Color(dist(rng), dist(rng), dist(rng)));
        }
    }
    return img;
}

TEST_CASE("BMP", "[bmp]") {
    Image img(KSmallSize, KSmallSize);
    img.SetPixel(0, 0, Color(KRed, KZero, KZero));
    img.SetPixel(1, 0, Color(KZero, KRed, KZero));
    img.SetPixel(0, 1, Color(KZero, KZero, KRed));
    img.SetPixel(1, 1, Color(KRed, KRed, KRed));

    BMPHeaders headers;
    headers.SetDimensions(img.GetWidth(), img.GetHeight());
    const std::string fname = "test_roundtrip.bmp";
    BMPWriter::Write(fname, img, headers);
    auto [loaded_img, loaded_headers] = BMPReader::Read(fname);
    std::remove(fname.c_str());

    REQUIRE(loaded_img.GetWidth() == img.GetWidth());
    REQUIRE(loaded_img.GetHeight() == img.GetHeight());
    for (size_t y = 0; y < img.GetHeight(); ++y) {
        for (size_t x = 0; x < img.GetWidth(); ++x) {
            Color orig = img.GetPixel(x, y);
            Color load = loaded_img.GetPixel(x, y);
            REQUIRE(orig.r_ == Approx(load.r_).epsilon(KEpsilon));
            REQUIRE(orig.g_ == Approx(load.g_).epsilon(KEpsilon));
            REQUIRE(orig.b_ == Approx(load.b_).epsilon(KEpsilon));
        }
    }
    REQUIRE(loaded_headers.GetInfoHeader().biWidth == static_cast<int32_t>(img.GetWidth()));
    REQUIRE(loaded_headers.GetInfoHeader().biHeight == static_cast<int32_t>(img.GetHeight()));
}

TEST_CASE("CropFilter", "[filter]") {
    Image img(KTestWidth, KTestHeight);
    for (size_t y = 0; y < KTestHeight; ++y) {
        for (size_t x = 0; x < KTestWidth; ++x) {
            img.SetPixel(x, y,
                         Color(static_cast<float>(x) / (KTestWidth - 1.0f),
                               static_cast<float>(y) / (KTestHeight - 1.0f), KHalf));
        }
    }
    CropFilter crop(KCropWidth, KCropHeight);
    Image cropped = crop.Apply(std::move(img));
    REQUIRE(cropped.GetWidth() == KCropWidth);
    REQUIRE(cropped.GetHeight() == KCropHeight);
    REQUIRE(cropped.GetPixel(0, 0).r_ == Approx(KZero).epsilon(KEpsilon));
    REQUIRE(cropped.GetPixel(KCropWidth - 1, KCropHeight - 1).r_ == Approx(KHalf).epsilon(KEpsilon));
}

TEST_CASE("GrayscaleFilter", "[filter]") {
    Image img(KTinySize, KTinySize);
    img.SetPixel(0, 0, Color(KPoint2, KPoint5, KPoint8));
    GrayscaleFilter gs;
    Image res = gs.Apply(std::move(img));
    float lum = KLuminanceRed * KPoint2 + KLuminanceGreen * KPoint5 + KLuminanceBlue * KPoint8;
    REQUIRE(res.GetPixel(0, 0).r_ == Approx(lum).epsilon(KPreciseEpsilon));
    REQUIRE(res.GetPixel(0, 0).g_ == Approx(lum).epsilon(KPreciseEpsilon));
    REQUIRE(res.GetPixel(0, 0).b_ == Approx(lum).epsilon(KPreciseEpsilon));
}

TEST_CASE("NegativeFilter", "[filter]") {
    Image img(KTinySize, KTinySize);
    img.SetPixel(0, 0, Color(KPoint2, KPoint5, KPoint8));
    NegativeFilter neg;
    Image res = neg.Apply(std::move(img));
    REQUIRE(res.GetPixel(0, 0).r_ == Approx(KRed - KPoint2).epsilon(KPreciseEpsilon));
    REQUIRE(res.GetPixel(0, 0).g_ == Approx(KRed - KPoint5).epsilon(KPreciseEpsilon));
    REQUIRE(res.GetPixel(0, 0).b_ == Approx(KRed - KPoint8).epsilon(KPreciseEpsilon));
}

TEST_CASE("SharpeningFilter", "[filter]") {
    Image img = RandomImage(KTestWidth, KTestHeight);
    SharpeningFilter filter;
    REQUIRE_NOTHROW(filter.Apply(std::move(img)));
}

TEST_CASE("EdgeDetectionFilter", "[filter]") {
    Image img = RandomImage(KTestWidth, KTestHeight);
    EdgeDetectionFilter filter(KEdgeThreshold);
    REQUIRE_NOTHROW(filter.Apply(std::move(img)));
}

TEST_CASE("GaussianBlurFilter", "[filter]") {
    Image img = RandomImage(KTestWidth, KTestHeight);
    GaussianBlurFilter filter(KBlurSigma);
    REQUIRE_NOTHROW(filter.Apply(std::move(img)));
}

TEST_CASE("GlassDistortionFilter", "[filter]") {
    Image texture(KTextureSize, KTextureSize);
    for (size_t y = 0; y < KTextureSize; ++y) {
        for (size_t x = 0; x < KTextureSize; ++x) {
            texture.SetPixel(x, y,
                             Color(static_cast<float>(x) / (KTextureSize - 1.0f),
                                   static_cast<float>(y) / (KTextureSize - 1.0f), KHalf));
        }
    }
    GlassDistortionFilter filter(KGlassScale, texture);
    Image img = RandomImage(KTestWidth, KTestHeight);
    REQUIRE_NOTHROW(filter.Apply(std::move(img)));
}

TEST_CASE("All filters do not crash on random images", "[filter]") {
    const size_t w = KTestWidth;
    const size_t h = KTestHeight;
    Image img = RandomImage(w, h);
    Image texture(KTextureSize, KTextureSize);
    for (size_t y = 0; y < KTextureSize; ++y) {
        for (size_t x = 0; x < KTextureSize; ++x) {
            texture.SetPixel(x, y,
                             Color(static_cast<float>(x) / (KTextureSize - 1.0f),
                                   static_cast<float>(y) / (KTextureSize - 1.0f), KHalf));
        }
    }

    CropFilter crop(KCropWidth, KCropHeight);
    GrayscaleFilter gs;
    NegativeFilter neg;
    SharpeningFilter sharp;
    EdgeDetectionFilter edge(KEdgeThreshold);
    GaussianBlurFilter blur(KBlurSigma);
    GlassDistortionFilter glass(KGlassScale, texture);

    REQUIRE_NOTHROW(crop.Apply(img));
    REQUIRE_NOTHROW(gs.Apply(img));
    REQUIRE_NOTHROW(neg.Apply(img));
    REQUIRE_NOTHROW(sharp.Apply(img));
    REQUIRE_NOTHROW(edge.Apply(img));
    REQUIRE_NOTHROW(blur.Apply(img));
    REQUIRE_NOTHROW(glass.Apply(img));
}

TEST_CASE("ArgumentParser", "[parser]") {
    char prog[] = "prog";
    char in[] = "in.bmp";
    char out[] = "out.bmp";
    char crop[] = "-crop";
    char w[] = "100";
    char h[] = "200";
    char gs[] = "-gs";
    char* argv[] = {prog, in, out, crop, w, h, gs};
    int argc = Argc;
    ParsedArgs args = ArgumentParser::Parse(argc, argv);
    REQUIRE(args.input_file == "in.bmp");
    REQUIRE(args.output_file == "out.bmp");
    REQUIRE(args.filters.size() == 2);
    REQUIRE(args.filters[0].name == "crop");
    REQUIRE(args.filters[0].params[0] == "100");
    REQUIRE(args.filters[1].name == "gs");
}

TEST_CASE("BMPReader throws on missing file", "[bmp]") {
    REQUIRE_THROWS_AS(BMPReader::Read("nonexistent.bmp"), BMPException);
}

TEST_CASE("BMPReader throws on non-BMP file", "[bmp]") {
    std::ofstream invalid("invalid.txt");
    invalid << "Random text";
    invalid.close();
    REQUIRE_THROWS_AS(BMPReader::Read("invalid.txt"), BMPException);
    std::remove("invalid.txt");
}