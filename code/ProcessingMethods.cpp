#include "ProcessingMethods.hpp"

cv::Mat ProcessingMethods::rollingGuidanceFilterFrame(cv::Mat frame) {
    cv::Mat result;
    cv::ximgproc::rollingGuidanceFilter(frame, result, 3, 25, 4);
    return result;
}

cv::Mat ProcessingMethods::weightedMedianFilterFrame(cv::Mat frame) {
    cv::Mat result;
    cv::ximgproc::weightedMedianFilter(frame, frame, result, 5, 0.5);
    return result;
}

cv::Mat ProcessingMethods::niBlackThresholdFrame(cv::Mat frame) {
    cv::Mat gray, result;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    cv::ximgproc::niBlackThreshold(gray, result, 255, cv::THRESH_BINARY, 15, 0.2, 0);
    return result;
}

cv::Mat ProcessingMethods::anisotropicDiffusionFrame(cv::Mat frame) {
    cv::Mat result;
    cv::ximgproc::anisotropicDiffusion(frame, result, 10, 0.1, 0.01);
    return result;
}

cv::Mat ProcessingMethods::GrayGaussprocessFrame(cv::Mat frame) {
    cv::Mat grayImage;
    cv::cvtColor(frame, grayImage, cv::COLOR_BGR2GRAY);
    cv::Mat blurredImage;
    cv::GaussianBlur(grayImage, blurredImage, cv::Size(5, 5), 0);
    return blurredImage;
}

cv::Mat ProcessingMethods::GaussprocessFrame(cv::Mat frame) {
    cv::Mat blurredImage;
    cv::GaussianBlur(frame, blurredImage, cv::Size(5, 5), 0);
    return blurredImage;
}

cv::Mat ProcessingMethods::MedianprocessFrame(cv::Mat frame) {
    cv::Mat blurredImage;
    cv::medianBlur(frame, blurredImage, 5);
    return blurredImage;
}

cv::Mat ProcessingMethods::bilateralprocessFrame(cv::Mat frame) {
    cv::Mat blurredImage;
    cv::bilateralFilter(frame, blurredImage, 9, 75, 75);
    return blurredImage;
}

cv::Mat ProcessingMethods::fastNlprocessFrame(cv::Mat frame) {
    cv::Mat blurredImage;
    cv::fastNlMeansDenoisingColored(frame, blurredImage, 10, 10, 21);
    return blurredImage;
}