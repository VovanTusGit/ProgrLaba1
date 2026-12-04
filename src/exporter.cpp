#include "exporter.h"

#include <fstream>
#include <stdexcept>
#include <string>

namespace {

void writeValue(std::ofstream& out, int value, int& lineLength) {
    const std::string text = std::to_string(value);
    const int extra = text.size() + (lineLength == 0 ? 0 : 1);

    if (lineLength + extra > 70) {
        out << '\n';
        lineLength = 0;
    }

    if (lineLength != 0) {
        out << ' ';
        ++lineLength;
    }

    out << text;
    lineLength += static_cast<int>(text.size());
}

void openOutput(std::ofstream& out, const std::string& filename) {
    out.open(filename);
    if (!out) {
        throw std::runtime_error("Не удалось открыть файл: " + filename);
    }
}

} // namespace

void P2Exporter::exportToFile(const Image& image, const std::string& filename) const {
    std::ofstream out;
    openOutput(out, filename);

    out << "P2\n";
    out << image.getWidth() << ' ' << image.getHeight() << "\n255\n";

    int lineLength = 0;
    for (const Color& pixel : image.getPixels()) {
        writeValue(out, pixel.toGrayscale(), lineLength);
    }
    out << '\n';
}

void P3Exporter::exportToFile(const Image& image, const std::string& filename) const {
    std::ofstream out;
    openOutput(out, filename);

    out << "P3\n";
    out << image.getWidth() << ' ' << image.getHeight() << "\n255\n";

    int lineLength = 0;
    for (const Color& pixel : image.getPixels()) {
        writeValue(out, pixel.r, lineLength);
        writeValue(out, pixel.g, lineLength);
        writeValue(out, pixel.b, lineLength);
    }
    out << '\n';
}
