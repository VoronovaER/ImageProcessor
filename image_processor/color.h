#pragma once
struct Color {
    float r_, g_, b_;
    Color() : r_(0), g_(0), b_(0) {
    }
    Color(float r, float g, float b) : r_(r), g_(g), b_(b) {
    }
};