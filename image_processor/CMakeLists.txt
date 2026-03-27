cmake_minimum_required(VERSION 3.16)
project(image_processor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(LIB_SOURCES
        argument_parser.cpp
        processor.cpp
        filter_factory.cpp
        filters/crop_filter.cpp
        filters/matrix/edge_detection_filter.cpp
        filters/gaussian_blur_filter.cpp
        filters/pixel/grayscale_filter.cpp
        filters/pixel/negative_filter.cpp
        filters/matrix/sharpening_filter.cpp
        image.cpp
        bmpreader.cpp
        bmpwriter.cpp
        filters/pixel/pixel_filter.cpp
        filters/matrix/matrix_filter.cpp
        bmp_headers.cpp
        filters/custom/glass_distortion.cpp
        filters/matrix/blur_box.cpp
)

add_library(image_processor_lib STATIC ${LIB_SOURCES})
target_compile_options(image_processor_lib PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_include_directories(image_processor_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(image_processor image_processor.cpp)
target_link_libraries(image_processor PRIVATE image_processor_lib)
target_compile_options(image_processor PRIVATE -Wall -Wextra -Wpedantic -Werror)

option(ENABLE_TESTS "Build tests" ON)
if (ENABLE_TESTS)
    add_executable(test_image_processor test.cpp)
    target_link_libraries(test_image_processor PRIVATE image_processor_lib)
    target_include_directories(test_image_processor PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_compile_options(test_image_processor PRIVATE -Wall -Wextra -Wpedantic)
    enable_testing()
    add_test(NAME test_image_processor COMMAND test_image_processor)
endif ()