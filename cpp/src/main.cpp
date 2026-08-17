#include <exception>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

namespace fs = std::filesystem;

cv::Mat loadImage(const fs::path& path) {
    cv::Mat image = cv::imread(path.string(), cv::IMREAD_COLOR);
    if (image.empty()) {
        throw std::runtime_error("Image not found at path: " + path.string());
    }
    return image;
}

cv::Mat toGray(const cv::Mat& image) {
    cv::Mat gray;
    cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
    return gray;
}

cv::Mat gaussianFilter(const cv::Mat& image, int kernelSize = 5) {
    if (kernelSize <= 0 || kernelSize % 2 == 0) {
        throw std::invalid_argument("Gaussian kernel size must be a positive odd number.");
    }

    cv::Mat filtered;
    cv::GaussianBlur(image, filtered, cv::Size(kernelSize, kernelSize), 0);
    return filtered;
}

void saveImage(const fs::path& path, const cv::Mat& image) {
    if (!cv::imwrite(path.string(), image)) {
        throw std::runtime_error("Failed to save image at path: " + path.string());
    }
}

int main(int argc, char* argv[]) {
    const fs::path defaultInput =
        "D:/Projects/wafer-defect-inspection/DeepPCB-master/fig/template.jpg";
    const fs::path defaultGrayOutput =
        "D:/Projects/wafer-defect-inspection/DeepPCB-master/fig/gray.jpg";
    const fs::path defaultFilteredOutput =
        "D:/Projects/wafer-defect-inspection/DeepPCB-master/fig/filtered.jpg";

    try {
        const fs::path inputPath = argc > 1 ? fs::path(argv[1]) : defaultInput;
        const fs::path grayOutputPath = argc > 2 ? fs::path(argv[2]) : defaultGrayOutput;
        const fs::path filteredOutputPath = argc > 3 ? fs::path(argv[3]) : defaultFilteredOutput;
        const int kernelSize = argc > 4 ? std::stoi(argv[4]) : 5;

        const cv::Mat image = loadImage(inputPath);
        const cv::Mat gray = toGray(image);
        const cv::Mat filtered = gaussianFilter(gray, kernelSize);

        saveImage(grayOutputPath, gray);
        saveImage(filteredOutputPath, filtered);

        std::cout << "Processing complete. Images saved." << '\n';
        std::cout << "Gray image: " << grayOutputPath.string() << '\n';
        std::cout << "Filtered image: " << filteredOutputPath.string() << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
