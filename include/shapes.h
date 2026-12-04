#pragma once

#include <stack>
#include <string>
#include <utility>
#include <vector>

#include "shape.h"

class Rectangle : public IShape {
private:
    int cx;
    int cy;
    int width;
    int height;
    Color outlineColor;
    Color fillColor;
    int thickness;
    bool filled;

public:
    Rectangle(int cx, int cy, int width, int height, Color outline,
              Color fill, int thickness = 1, bool filled = false);
    void draw(Canvas& canvas) const override;
};

class NestedSquares : public IShape {
private:
    int cx;
    int cy;
    int startSide;
    int count;
    int step;
    Color startColor;
    Color endColor;
    int thickness;

public:
    NestedSquares(int cx, int cy, int side, int count, int step,
                  Color startColor, Color endColor, int thickness = 1);
    void draw(Canvas& canvas) const override;
};

class LineSegment : public IShape {
private:
    int x0;
    int y0;
    int x1;
    int y1;
    Color color;
    int thickness;
    bool useWu;

    void drawWu(Canvas& canvas) const;
    void drawBresenham(Canvas& canvas) const;

public:
    LineSegment(int x0, int y0, int x1, int y1, Color color,
                int thickness = 1, bool useWu = false);
    void draw(Canvas& canvas) const override;
};

struct Point {
    int x = 0;
    int y = 0;
};

class Polygon : public IShape {
private:
    std::vector<Point> points;
    Color outlineColor;
    int thickness;
    bool useWu;

public:
    Polygon(std::vector<Point> points, Color outline,
            int thickness = 1, bool useWu = false);
    void draw(Canvas& canvas) const override;
};

class FloodFill : public IShape {
private:
    int seedX;
    int seedY;
    Color fillColor;
    double tolerance;

public:
    FloodFill(int x, int y, Color fill, double tolerance = 0.0);
    void draw(Canvas& canvas) const override;
};

class TruchetBoard : public IShape {
private:
    int cellsX;
    int cellsY;
    Color color0;
    Color color1;
    Color arcColor;
    int arcThickness;

    void drawArc(Canvas& canvas, int cx, int cy, int radius,
                 int minX, int maxX, int minY, int maxY) const;

public:
    TruchetBoard(int cellsX, int cellsY, Color color0, Color color1,
                 Color arcColor, int arcThickness = 2);
    void draw(Canvas& canvas) const override;
};

enum class GradientDirection {
    Horizontal,
    Vertical,
    Diagonal,
    Radial
};

struct ColorStop {
    double position;
    Color color;
};

class MultiPointGradient : public IShape {
private:
    std::vector<ColorStop> stops;
    GradientDirection direction;
    int centerX;
    int centerY;
    double radius;

    double parameter(int x, int y, const Canvas& canvas) const;
    Color interpolate(double t) const;

public:
    MultiPointGradient(std::vector<ColorStop> stops,
                       GradientDirection direction,
                       int centerX = 0, int centerY = 0, double radius = 1.0);
    void draw(Canvas& canvas) const override;
};

class ImageFilter {
public:
    static void sepia(Image& image);
    static void invert(Image& image);
    static void contrast(Image& image, double factor);
};
