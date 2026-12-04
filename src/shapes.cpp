#include "shapes.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

Rectangle::Rectangle(int cx, int cy, int width, int height, Color outline,
                     Color fill, int thickness, bool filled)
    : cx(cx),
      cy(cy),
      width(width),
      height(height),
      outlineColor(outline),
      fillColor(fill),
      thickness(thickness),
      filled(filled) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Ширина и высота должны быть положительными");
    }
    if (thickness < 1) {
        throw std::invalid_argument("Толщина линии должна быть не меньше 1");
    }
}

void Rectangle::draw(Canvas& canvas) const {
    const int xMin = cx - width / 2;
    const int yMin = cy - height / 2;
    const int xMax = xMin + width - 1;
    const int yMax = yMin + height - 1;

    if (filled) {
        for (int y = yMin; y <= yMax; ++y) {
            for (int x = xMin; x <= xMax; ++x) {
                canvas.drawPixel(x, y, fillColor);
            }
        }
    }

    for (int t = 0; t < thickness; ++t) {
        for (int x = xMin; x <= xMax; ++x) {
            canvas.drawPixel(x, yMin + t, outlineColor);
            canvas.drawPixel(x, yMax - t, outlineColor);
        }
        for (int y = yMin; y <= yMax; ++y) {
            canvas.drawPixel(xMin + t, y, outlineColor);
            canvas.drawPixel(xMax - t, y, outlineColor);
        }
    }
}

NestedSquares::NestedSquares(int cx, int cy, int side, int count, int step,
                             Color startColor, Color endColor, int thickness)
    : cx(cx),
      cy(cy),
      startSide(side),
      count(count),
      step(step),
      startColor(startColor),
      endColor(endColor),
      thickness(thickness) {
    if (side <= 0 || count <= 0) {
        throw std::invalid_argument("Сторона и количество квадратов должны быть положительными");
    }
    if (step < 0) {
        throw std::invalid_argument("Шаг уменьшения не может быть отрицательным");
    }
    if (thickness < 1) {
        throw std::invalid_argument("Толщина линии должна быть не меньше 1");
    }
}

void NestedSquares::draw(Canvas& canvas) const {
    for (int i = 0; i < count; ++i) {
        const int side = startSide - 2 * i * step;
        if (side <= 0) {
            break;
        }

        const double t = count == 1 ? 0.0 : static_cast<double>(i) / (count - 1);
        const Color color = startColor.lerp(endColor, t);
        Rectangle square(cx, cy, side, side, color, Color(), thickness, false);
        square.draw(canvas);
    }
}

LineSegment::LineSegment(int x0, int y0, int x1, int y1, Color color,
                         int thickness, bool useWu)
    : x0(x0), y0(y0), x1(x1), y1(y1), color(color), thickness(thickness), useWu(useWu) {
    if (thickness < 1) {
        throw std::invalid_argument("Толщина линии должна быть не меньше 1");
    }
}

void LineSegment::draw(Canvas& canvas) const {
    if (useWu) {
        drawWu(canvas);
    } else {
        drawBresenham(canvas);
    }
}

void LineSegment::drawBresenham(Canvas& canvas) const {
    int x = x0;
    int y = y0;
    const int dx = std::abs(x1 - x0);
    const int dy = std::abs(y1 - y0);
    const int sx = x0 < x1 ? 1 : -1;
    const int sy = y0 < y1 ? 1 : -1;
    int error = dx - dy;
    const int radius = (thickness - 1) / 2;

    while (true) {
        for (int oy = -radius; oy <= radius; ++oy) {
            for (int ox = -radius; ox <= radius; ++ox) {
                if (radius == 0 || ox * ox + oy * oy <= radius * radius + radius) {
                    canvas.drawPixel(x + ox, y + oy, color);
                }
            }
        }

        if (x == x1 && y == y1) {
            break;
        }

        const int twiceError = 2 * error;
        if (twiceError > -dy) {
            error -= dy;
            x += sx;
        }
        if (twiceError < dx) {
            error += dx;
            y += sy;
        }
    }
}

void LineSegment::drawWu(Canvas& canvas) const {
    double startX = x0;
    double startY = y0;
    double endX = x1;
    double endY = y1;

    bool steep = std::abs(endY - startY) > std::abs(endX - startX);
    if (steep) {
        std::swap(startX, startY);
        std::swap(endX, endY);
    }
    if (startX > endX) {
        std::swap(startX, endX);
        std::swap(startY, endY);
    }

    const double dx = endX - startX;
    const double dy = endY - startY;
    const double gradient = dx == 0.0 ? 1.0 : dy / dx;

    auto plot = [&](int x, int y, double intensity) {
        if (intensity <= 0.0) {
            return;
        }
        const int alpha = static_cast<int>(std::lround(255.0 * clampDouble(intensity, 0.0, 1.0)));
        Color c(color.r, color.g, color.b, alpha);
        if (steep) {
            canvas.drawPixel(y, x, c);
        } else {
            canvas.drawPixel(x, y, c);
        }
    };

    double xEnd = std::round(startX);
    double yEnd = startY + gradient * (xEnd - startX);
    const double xGap = 1.0 - std::fmod(startX + 0.5, 1.0);
    const int xPixel1 = static_cast<int>(xEnd);
    const int yPixel1 = static_cast<int>(std::floor(yEnd));
    const double fraction1 = yEnd - std::floor(yEnd);
    plot(xPixel1, yPixel1, (1.0 - fraction1) * xGap);
    plot(xPixel1, yPixel1 + 1, fraction1 * xGap);

    double interY = yEnd + gradient;

    xEnd = std::round(endX);
    yEnd = endY + gradient * (xEnd - endX);
    const double endGap = std::fmod(endX + 0.5, 1.0);
    const int xPixel2 = static_cast<int>(xEnd);
    const int yPixel2 = static_cast<int>(std::floor(yEnd));
    const double fraction2 = yEnd - std::floor(yEnd);
    plot(xPixel2, yPixel2, (1.0 - fraction2) * endGap);
    plot(xPixel2, yPixel2 + 1, fraction2 * endGap);

    for (int x = xPixel1 + 1; x < xPixel2; ++x) {
        const double fraction = interY - std::floor(interY);
        plot(x, static_cast<int>(std::floor(interY)), 1.0 - fraction);
        plot(x, static_cast<int>(std::floor(interY)) + 1, fraction);
        interY += gradient;
    }
}

Polygon::Polygon(std::vector<Point> points, Color outline, int thickness, bool useWu)
    : points(std::move(points)), outlineColor(outline), thickness(thickness), useWu(useWu) {
    if (this->points.size() < 3) {
        throw std::invalid_argument("В многоугольнике должно быть не менее трех вершин");
    }
    if (thickness < 1) {
        throw std::invalid_argument("Толщина линии должна быть не меньше 1");
    }
}

void Polygon::draw(Canvas& canvas) const {
    for (std::size_t i = 0; i < points.size(); ++i) {
        const Point& first = points[i];
        const Point& second = points[(i + 1) % points.size()];
        LineSegment edge(first.x, first.y, second.x, second.y,
                         outlineColor, thickness, useWu);
        edge.draw(canvas);
    }
}

FloodFill::FloodFill(int x, int y, Color fill, double tolerance)
    : seedX(x), seedY(y), fillColor(fill), tolerance(tolerance) {
    if (tolerance < 0.0) {
        throw std::invalid_argument("Допуск цвета не может быть отрицательным");
    }
}

void FloodFill::draw(Canvas& canvas) const {
    Image& image = canvas.getImage();
    if (!image.inBounds(seedX, seedY)) {
        throw std::out_of_range("Затравочная точка находится вне холста");
    }

    const Color targetColor = image.getPixel(seedX, seedY);
    if (targetColor.distance(fillColor) <= tolerance) {
        return;
    }

    const int width = image.getWidth();
    const int height = image.getHeight();
    std::vector<bool> visited(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), false);
    std::stack<Point> stack;
    stack.push({seedX, seedY});
    visited[static_cast<std::size_t>(seedY) * static_cast<std::size_t>(width) +
            static_cast<std::size_t>(seedX)] = true;

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    while (!stack.empty()) {
        const Point point = stack.top();
        stack.pop();
        image.setPixel(point.x, point.y, fillColor);

        for (int i = 0; i < 4; ++i) {
            const int nx = point.x + dx[i];
            const int ny = point.y + dy[i];
            if (!image.inBounds(nx, ny)) {
                continue;
            }

            const std::size_t index = static_cast<std::size_t>(ny) * static_cast<std::size_t>(width) +
                                      static_cast<std::size_t>(nx);
            if (visited[index]) {
                continue;
            }

            if (image.getPixel(nx, ny).distance(targetColor) <= tolerance) {
                visited[index] = true;
                stack.push({nx, ny});
            }
        }
    }
}

TruchetBoard::TruchetBoard(int cellsX, int cellsY, Color color0,
                           Color color1, Color arcColor, int arcThickness)
    : cellsX(cellsX),
      cellsY(cellsY),
      color0(color0),
      color1(color1),
      arcColor(arcColor),
      arcThickness(arcThickness) {
    if (cellsX <= 0 || cellsY <= 0) {
        throw std::invalid_argument("Количество ячеек должно быть положительным");
    }
    if (arcThickness < 1) {
        throw std::invalid_argument("Толщина дуги должна быть не меньше 1");
    }
}

void TruchetBoard::drawArc(Canvas& canvas, int cx, int cy, int radius,
                           int minX, int maxX, int minY, int maxY) const {
    for (int y = minY; y <= maxY; ++y) {
        for (int x = minX; x <= maxX; ++x) {
            const double distance = std::hypot(static_cast<double>(x - cx),
                                               static_cast<double>(y - cy));
            const double difference = std::abs(distance - radius);
            const double halfThickness = arcThickness / 2.0;
            const double coverage = 1.0 - std::max(0.0, difference - halfThickness + 0.5);
            if (coverage > 0.0 && difference <= halfThickness + 0.5) {
                canvas.drawPixel(x, y, Color(arcColor.r, arcColor.g, arcColor.b,
                                             static_cast<int>(std::lround(255.0 * clampDouble(coverage, 0.0, 1.0)))));
            }
        }
    }
}

void TruchetBoard::draw(Canvas& canvas) const {
    const int width = canvas.getWidth();
    const int height = canvas.getHeight();
    const int cellWidth = width / cellsX;
    const int cellHeight = height / cellsY;

    for (int j = 0; j < cellsY; ++j) {
        for (int i = 0; i < cellsX; ++i) {
            const int x0 = i * cellWidth;
            const int y0 = j * cellHeight;
            const int x1 = (i == cellsX - 1) ? width - 1 : x0 + cellWidth - 1;
            const int y1 = (j == cellsY - 1) ? height - 1 : y0 + cellHeight - 1;
            const Color background = ((i + j) % 2 == 0) ? color0 : color1;

            for (int y = y0; y <= y1; ++y) {
                for (int x = x0; x <= x1; ++x) {
                    canvas.drawPixel(x, y, background);
                }
            }

            const int radius = std::min(cellWidth, cellHeight) / 2;
            if ((i * j) % 2 == 0) {
                drawArc(canvas, x0, y0, radius, x0, x1, y0, y1);
                drawArc(canvas, x1, y1, radius, x0, x1, y0, y1);
            } else {
                drawArc(canvas, x1, y0, radius, x0, x1, y0, y1);
                drawArc(canvas, x0, y1, radius, x0, x1, y0, y1);
            }
        }
    }
}

MultiPointGradient::MultiPointGradient(std::vector<ColorStop> stops,
                                       GradientDirection direction,
                                       int centerX, int centerY, double radius)
    : stops(std::move(stops)),
      direction(direction),
      centerX(centerX),
      centerY(centerY),
      radius(radius) {
    if (this->stops.size() < 2) {
        throw std::invalid_argument("Для градиента нужно минимум две опорные точки");
    }
    for (const ColorStop& stop : this->stops) {
        if (stop.position < 0.0 || stop.position > 1.0) {
            throw std::invalid_argument("Позиция опорной точки должна быть в [0, 1]");
        }
    }
    for (std::size_t i = 1; i < this->stops.size(); ++i) {
        if (this->stops[i - 1].position > this->stops[i].position) {
            throw std::invalid_argument("Опорные точки должны быть отсортированы");
        }
    }
    if (radius <= 0.0) {
        throw std::invalid_argument("Радиус радиального градиента должен быть положительным");
    }
}

double MultiPointGradient::parameter(int x, int y, const Canvas& canvas) const {
    const double width = static_cast<double>(std::max(1, canvas.getWidth() - 1));
    const double height = static_cast<double>(std::max(1, canvas.getHeight() - 1));

    switch (direction) {
        case GradientDirection::Horizontal:
            return clampDouble(static_cast<double>(x) / width, 0.0, 1.0);
        case GradientDirection::Vertical:
            return clampDouble(static_cast<double>(y) / height, 0.0, 1.0);
        case GradientDirection::Diagonal:
            return clampDouble((static_cast<double>(x) / width + static_cast<double>(y) / height) / 2.0,
                               0.0, 1.0);
        case GradientDirection::Radial:
            return clampDouble(std::hypot(static_cast<double>(x - centerX),
                                          static_cast<double>(y - centerY)) / radius,
                               0.0, 1.0);
    }

    return 0.0;
}

Color MultiPointGradient::interpolate(double t) const {
    t = clampDouble(t, 0.0, 1.0);
    if (t <= stops.front().position) {
        return stops.front().color;
    }
    if (t >= stops.back().position) {
        return stops.back().color;
    }

    for (std::size_t i = 1; i < stops.size(); ++i) {
        if (t <= stops[i].position) {
            const ColorStop& left = stops[i - 1];
            const ColorStop& right = stops[i];
            const double interval = right.position - left.position;
            const double localT = interval == 0.0 ? 0.0 : (t - left.position) / interval;
            return left.color.lerp(right.color, localT);
        }
    }

    return stops.back().color;
}

void MultiPointGradient::draw(Canvas& canvas) const {
    for (int y = 0; y < canvas.getHeight(); ++y) {
        for (int x = 0; x < canvas.getWidth(); ++x) {
            canvas.getImage().setPixel(x, y, interpolate(parameter(x, y, canvas)));
        }
    }
}

void ImageFilter::sepia(Image& image) {
    for (Color& pixel : image.getPixels()) {
        const double r = pixel.r;
        const double g = pixel.g;
        const double b = pixel.b;
        pixel.r = clampInt(static_cast<int>(std::lround(0.393 * r + 0.769 * g + 0.189 * b)), 0, 255);
        pixel.g = clampInt(static_cast<int>(std::lround(0.349 * r + 0.686 * g + 0.168 * b)), 0, 255);
        pixel.b = clampInt(static_cast<int>(std::lround(0.272 * r + 0.534 * g + 0.131 * b)), 0, 255);
    }
}

void ImageFilter::invert(Image& image) {
    for (Color& pixel : image.getPixels()) {
        pixel.r = 255 - pixel.r;
        pixel.g = 255 - pixel.g;
        pixel.b = 255 - pixel.b;
    }
}

void ImageFilter::contrast(Image& image, double factor) {
    if (factor < 0.0) {
        throw std::invalid_argument("Коэффициент контрастности не может быть отрицательным");
    }

    for (Color& pixel : image.getPixels()) {
        pixel.r = clampInt(static_cast<int>(std::lround((pixel.r - 128) * factor + 128)), 0, 255);
        pixel.g = clampInt(static_cast<int>(std::lround((pixel.g - 128) * factor + 128)), 0, 255);
        pixel.b = clampInt(static_cast<int>(std::lround((pixel.b - 128) * factor + 128)), 0, 255);
    }
}
