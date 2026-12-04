#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

inline int clampInt(int value, int minValue, int maxValue) {
    return std::max(minValue, std::min(value, maxValue));
}

inline double clampDouble(double value, double minValue, double maxValue) {
    return std::max(minValue, std::min(value, maxValue));
}

struct Color {
    int r = 0;
    int g = 0;
    int b = 0;
    int a = 255;

    Color() = default;

    Color(int red, int green, int blue, int alpha = 255)
        : r(clampInt(red, 0, 255)),
          g(clampInt(green, 0, 255)),
          b(clampInt(blue, 0, 255)),
          a(clampInt(alpha, 0, 255)) {}

    int toGrayscale() const {
        return clampInt(static_cast<int>(std::lround(0.299 * r + 0.587 * g + 0.114 * b)),
                        0, 255);
    }

    Color lerp(const Color& other, double t) const {
        t = clampDouble(t, 0.0, 1.0);
        return Color(
            static_cast<int>(std::lround(r + (other.r - r) * t)),
            static_cast<int>(std::lround(g + (other.g - g) * t)),
            static_cast<int>(std::lround(b + (other.b - b) * t)),
            static_cast<int>(std::lround(a + (other.a - a) * t)));
    }

    Color blend(const Color& src) const {
        const double srcAlpha = src.a / 255.0;
        const double dstAlpha = a / 255.0;
        const double outAlpha = srcAlpha + dstAlpha * (1.0 - srcAlpha);

        if (outAlpha <= 1e-9) {
            return Color(0, 0, 0, 0);
        }

        return Color(
            static_cast<int>(std::lround(
                (src.r * srcAlpha + r * dstAlpha * (1.0 - srcAlpha)) / outAlpha)),
            static_cast<int>(std::lround(
                (src.g * srcAlpha + g * dstAlpha * (1.0 - srcAlpha)) / outAlpha)),
            static_cast<int>(std::lround(
                (src.b * srcAlpha + b * dstAlpha * (1.0 - srcAlpha)) / outAlpha)),
            static_cast<int>(std::lround(outAlpha * 255.0)));
    }

    double distance(const Color& other) const {
        const double dr = static_cast<double>(r - other.r);
        const double dg = static_cast<double>(g - other.g);
        const double db = static_cast<double>(b - other.b);
        return std::sqrt(dr * dr + dg * dg + db * db);
    }

    bool operator==(const Color& other) const {
        return r == other.r && g == other.g && b == other.b && a == other.a;
    }

    bool operator!=(const Color& other) const {
        return !(*this == other);
    }
};
