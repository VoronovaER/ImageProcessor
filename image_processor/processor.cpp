#include "processor.h"
#include "filters/crop_filter.h"
#include "filters/matrix/edge_detection_filter.h"
#include "filters/gaussian_blur_filter.h"
#include "filters/pixel/grayscale_filter.h"
#include "filters/pixel/negative_filter.h"
#include "filters/matrix/sharpening_filter.h"
#include "filters/custom/glass_distortion.h"
#include "image.h"
#include "bmpreader.h"
#include "bmpwriter.h"
#include "filters/matrix/blur_box.h"

ImageProcessor::ImageProcessor() {
    factory_.Register("crop", CropFilter::Create);
    factory_.Register("gs", GrayscaleFilter::Create);
    factory_.Register("neg", NegativeFilter::Create);
    factory_.Register("sharp", SharpeningFilter::Create);
    factory_.Register("edge", EdgeDetectionFilter::Create);
    factory_.Register("blur", GaussianBlurFilter::Create);
    factory_.Register("glass", GlassDistortionFilter::Create);
    factory_.Register("blurbox", BlurBox::Create);
}
void ImageProcessor::Process(const ParsedArgs& args) {
    auto [image, headers] = BMPReader::Read(args.input_file);

    for (const auto& [name, params] : args.filters) {
        const auto filter = factory_.Create(name, params);
        image = filter->Apply(std::move(image));
    }

    BMPWriter::Write(args.output_file, image, headers);
}