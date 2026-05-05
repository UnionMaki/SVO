#include "FrameParametres.hpp"

std::pair<int, int> FrameParametres::getScreenResolution() {

    cv::namedWindow("temp", cv::WINDOW_NORMAL);
    cv::setWindowProperty("temp", cv::WND_PROP_FULLSCREEN, cv::WINDOW_FULLSCREEN);
    
    cv::Rect screenRect = cv::getWindowImageRect("temp");
    cv::destroyWindow("temp");
    
    return {screenRect.width, screenRect.height};
}

void FrameParametres::SetPos() {
    auto [xscreen, yscreen] = getScreenResolution();

    height = yscreen;
    width = xscreen / 2;

    x = 0;
    y = 0;

    gap = 0;
}

FrameParametres::FrameParametres() {
    SetPos();
}