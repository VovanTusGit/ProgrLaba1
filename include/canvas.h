#pragma once

#include "color.h"
#include "image.h"

class Canvas {
private:
    Image& image;
    Color penColor = Color(255, 255, 255);
    Color fillColor = Color(0, 0, 0);

public:
    explicit Canvas(Image& target) : image(target) {}

    int getWidth() const { return image.getWidth(); }
    int getHeight() const { return image.getHeight(); }

    Image& getImage() { return image; }
    const Image& getImage() const { return image; }

    void setPenColor(const Color& color) { penColor = color; }
    Color getPenColor() const { return penColor; }

    void setFillColor(const Color& color) { fillColor = color; }
    Color getFillColor() const { return fillColor; }

    void clear(const Color& color) { image.clear(color); }

    void drawPixel(int x, int y, const Color& color) {
        if (!image.inBounds(x, y)) {
            return;
        }
        image.setPixel(x, y, image.getPixel(x, y).blend(color));
    }

    void drawPixel(int x, int y) {
        drawPixel(x, y, penColor);
    }
};
