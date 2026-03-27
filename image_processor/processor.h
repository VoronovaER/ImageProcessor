#pragma once
#include "argument_parser.h"
#include "filter_factory.h"
class ImageProcessor {
public:
    ImageProcessor();
    void Process(const ParsedArgs& args);

private:
    FilterFactory factory_;
};