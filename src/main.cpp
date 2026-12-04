#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#include "canvas.h"
#include "color.h"
#include "exporter.h"
#include "image.h"
#include "shapes.h"

Color readColor(const std::string& prompt) {
    std::cout << prompt << " (R G B 0..255): ";
    int r = 0;
    int g = 0;
    int b = 0;

    if (!(std::cin >> r >> g >> b)) {
        throw std::invalid_argument("Invalid color");
    }
    if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        throw std::invalid_argument("Color components must be in the range 0..255");
    }

    return Color(r, g, b);
}

std::unique_ptr<IPNMExporter> createExporter(int format) {
    if (format == 1) {
        return std::make_unique<P3Exporter>();
    }
    if (format == 2) {
        return std::make_unique<P2Exporter>();
    }
    throw std::invalid_argument("Format must be 1 or 2");
}

void saveImage(const Image& image) {
    std::cout << "Format (1 - PPM P3, 2 - PGM P2): ";
    int format = 0;
    if (!(std::cin >> format)) {
        throw std::invalid_argument("Invalid format");
    }

    std::cout << "File name: ";
    std::string filename;
    if (!(std::cin >> filename)) {
        throw std::invalid_argument("Invalid file name");
    }

    createExporter(format)->exportToFile(image, filename);
    std::cout << "[Success] File saved: " << filename << '\n';
}

std::pair<int, int> readSize() {
    std::cout << "Canvas width and height: ";
    int width = 0;
    int height = 0;
    if (!(std::cin >> width >> height)) {
        throw std::invalid_argument("Invalid dimensions");
    }
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Dimensions must be positive");
    }
    return {width, height};
}

void task1() {
    const auto [width, height] = readSize();
    const Color background = readColor("Background color");
    Image image(width, height, background);
    Canvas canvas(image);

    std::cout << "1 - Rectangle, 2 - Nested squares: ";
    int type = 0;
    if (!(std::cin >> type) || (type != 1 && type != 2)) {
        throw std::invalid_argument("Invalid shape type");
    }

    if (type == 1) {
        int cx = 0;
        int cy = 0;
        int rectangleWidth = 0;
        int rectangleHeight = 0;
        int thickness = 1;
        int filled = 0;

        std::cout << "Center cx cy: ";
        std::cin >> cx >> cy;
        std::cout << "Width and height: ";
        std::cin >> rectangleWidth >> rectangleHeight;
        std::cout << "Outline thickness: ";
        std::cin >> thickness;
        std::cout << "Fill (1 - yes, 0 - no): ";
        std::cin >> filled;

        const Color outline = readColor("Outline color");
        Color fill;
        if (filled == 1) {
            fill = readColor("Fill color");
        }

        Rectangle rectangle(cx, cy, rectangleWidth, rectangleHeight,
                            outline, fill, thickness, filled == 1);
        rectangle.draw(canvas);
    } else {
        int cx = width / 2;
        int cy = height / 2;
        int side = 0;
        int count = 0;
        int step = 0;
        int thickness = 1;

        std::cout << "Center cx cy: ";
        std::cin >> cx >> cy;
        std::cout << "Initial side length, number of squares, step: ";
        std::cin >> side >> count >> step;
        std::cout << "Thickness: ";
        std::cin >> thickness;

        const Color start = readColor("Start color");
        const Color end = readColor("End color");
        NestedSquares squares(cx, cy, side, count, step, start, end, thickness);
        squares.draw(canvas);
    }

    saveImage(image);
}

void task2() {
    const auto [width, height] = readSize();
    const Color background = readColor("Background color");
    Image image(width, height, background);
    Canvas canvas(image);

    int x0 = 0;
    int y0 = 0;
    int x1 = 0;
    int y1 = 0;
    std::cout << "Point A (x0 y0): ";
    std::cin >> x0 >> y0;
    std::cout << "Point B (x1 y1): ";
    std::cin >> x1 >> y1;
    std::cout << "Algorithm (1 - Wu, 2 - Bresenham): ";

    int algorithm = 0;
    std::cin >> algorithm;
    if (algorithm != 1 && algorithm != 2) {
        throw std::invalid_argument("Algorithm must be 1 or 2");
    }

    int thickness = 1;
    if (algorithm == 2) {
        std::cout << "Line thickness: ";
        std::cin >> thickness;
    }

    const Color lineColor = readColor("Line color");
    LineSegment line(x0, y0, x1, y1, lineColor, thickness, algorithm == 1);
    line.draw(canvas);
    saveImage(image);
}

void task3() {
    const auto [width, height] = readSize();
    const Color background = readColor("Background color");
    Image image(width, height, background);
    Canvas canvas(image);

    std::vector<Point> polygonPoints = {
        {width / 5, height / 4},
        {4 * width / 5, height / 4},
        {3 * width / 4, 3 * height / 4},
        {width / 4, 3 * height / 4}
    };

    const Color outline = readColor("Polygon outline color");
    Polygon polygon(polygonPoints, outline, 2, false);
    polygon.draw(canvas);

    int seedX = width / 2;
    int seedY = height / 2;
    std::cout << "Seed point x y: ";
    std::cin >> seedX >> seedY;
    std::cout << "Color tolerance epsilon: ";
    double epsilon = 0.0;
    std::cin >> epsilon;
    const Color fill = readColor("Fill color");

    FloodFill flood(seedX, seedY, fill, epsilon);
    flood.draw(canvas);
    saveImage(image);
}

GradientDirection readDirection() {
    std::cout << "Direction (1 - horizontal, 2 - vertical, "
                 "3 - diagonal, 4 - radial): ";
    int direction = 0;
    std::cin >> direction;
    switch (direction) {
        case 1:
            return GradientDirection::Horizontal;
        case 2:
            return GradientDirection::Vertical;
        case 3:
            return GradientDirection::Diagonal;
        case 4:
            return GradientDirection::Radial;
        default:
            throw std::invalid_argument("Invalid gradient direction");
    }
}

void task4() {
    const auto [width, height] = readSize();
    const GradientDirection direction = readDirection();

    std::cout << "Number of color control points K (>= 2): ";
    int count = 0;
    std::cin >> count;
    if (count < 2) {
        throw std::invalid_argument("K must be at least 2");
    }

    std::vector<ColorStop> stops;
    stops.reserve(static_cast<std::size_t>(count));

    for (int i = 0; i < count; ++i) {
        const double position = count == 1 ? 0.0 : static_cast<double>(i) / (count - 1);
        std::cout << "Stop " << i << ":\n";
        stops.push_back({position, readColor("  Color")});
    }

    int centerX = width / 2;
    int centerY = height / 2;
    double radius = std::min(width, height) / 2.0;
    if (direction == GradientDirection::Radial) {
        std::cout << "Radial gradient center x y: ";
        std::cin >> centerX >> centerY;
        std::cout << "Radius: ";
        std::cin >> radius;
    }

    Image gradient(width, height, Color());
    Canvas canvas(gradient);
    MultiPointGradient shape(stops, direction, centerX, centerY, radius);
    shape.draw(canvas);

    P3Exporter exporter;
    exporter.exportToFile(gradient, "gradient_original.ppm");
    std::cout << "Saved: gradient_original.ppm\n";

    std::cout << "Filter (1 - Sepia, 2 - Invert, 3 - Contrast, 4 - no filter): ";
    int filter = 0;
    std::cin >> filter;

    if (filter == 1) {
        ImageFilter::sepia(gradient);
        exporter.exportToFile(gradient, "gradient_sepia.ppm");
    } else if (filter == 2) {
        ImageFilter::invert(gradient);
        exporter.exportToFile(gradient, "gradient_invert.ppm");
    } else if (filter == 3) {
        std::cout << "Contrast factor (>0): ";
        double factor = 1.0;
        std::cin >> factor;
        ImageFilter::contrast(gradient, factor);
        exporter.exportToFile(gradient, "gradient_contrast.ppm");
    } else if (filter != 4) {
        throw std::invalid_argument("Invalid filter");
    }

    std::cout << "Gradient generated.\n";
}

void printMenu() {
    std::cout << "\n=== Netpbm Generator (C++17) ===\n"
              << "1. Rectangle and nested squares\n"
              << "2. Line segment: Wu / thick Bresenham\n"
              << "3. Polygon + Flood Fill\n"
              << "4. Variant 1: multi-point RGB gradient and filters\n"
              << "0. Exit\n"
              << "Select an option: ";
}

int main() {
    while (true) {
        printMenu();

        int choice = -1;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "[Error] Enter a menu option number.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Program finished.\n";
            return 0;
        }

        try {
            switch (choice) {
                case 1:
                    task1();
                    break;
                case 2:
                    task2();
                    break;
                case 3:
                    task3();
                    break;
                case 4:
                    task4();
                    break;
                default:
                    throw std::invalid_argument("Unknown menu option");
            }
        } catch (const std::invalid_argument& error) {
            std::cerr << "[Input error] " << error.what() << '\n';
        } catch (const std::out_of_range& error) {
            std::cerr << "[Range error] " << error.what() << '\n';
        } catch (const std::runtime_error& error) {
            std::cerr << "[File error] " << error.what() << '\n';
        } catch (const std::exception& error) {
            std::cerr << "[Error] " << error.what() << '\n';
        }

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}