#include "image.h"

#include <algorithm>
#include <cstdint>
#include <limits>

Image::Image(int w, int h, Color background) {
    if (w <= 0 || h <= 0) {
        throw std::invalid_argument("Размеры изображения должны быть положительными");
    }

    const std::uint64_t area = static_cast<std::uint64_t>(w) * static_cast<std::uint64_t>(h);
    if (area > std::numeric_limits<std::size_t>::max()) {
        throw std::invalid_argument("Слишком большой холст");
    }

    width = w;
    height = h;
    pixels.assign(static_cast<std::size_t>(area), background);
}

Color Image::at(int x, int y) const {
    if (!inBounds(x, y)) {
        throw std::out_of_range("Координаты пикселя находятся вне изображения");
    }
    return pixels[index(x, y)];
}

void Image::setPixelStrict(int x, int y, const Color& color) {
    if (!inBounds(x, y)) {
        throw std::out_of_range("Координаты пикселя находятся вне изображения");
    }
    pixels[index(x, y)] = color;
}

bool Image::setPixel(int x, int y, const Color& color) {
    if (!inBounds(x, y)) {
        return false;
    }
    pixels[index(x, y)] = color;
    return true;
}

Color Image::getPixel(int x, int y) const {
    if (!inBounds(x, y)) {
        return Color();
    }
    return pixels[index(x, y)];
}

void Image::clear(const Color& color) {
    std::fill(pixels.begin(), pixels.end(), color);
}
