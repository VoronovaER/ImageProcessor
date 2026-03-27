#pragma once
#include <stdexcept>

class ImageProcessorException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class ArgumentException : public ImageProcessorException {
public:
    using ImageProcessorException::ImageProcessorException;
};

class FilterException : public ImageProcessorException {
public:
    using ImageProcessorException::ImageProcessorException;
};

class BMPException : public ImageProcessorException {
public:
    using ImageProcessorException::ImageProcessorException;
};