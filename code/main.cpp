#include <string>
#include <iostream>
#include "ProcessedVideo.hpp"
#include "TestingMetods.hpp"
#include "ProcessingMethods.hpp"

using namespace std;

int main() {
    ProcessedVideo Video;
    ProcessedVideo Video_test;
    const string filepath = "x.avi"; //Вставьте свой путь
    // Video.processChunk("rtsp://localhost:8554/mystream", ProcessingMethods::bilateralprocessFrame);
    Video_test.processChunk(filepath, TestingMetods::bilateralSharpCross);
    Video_test.PlayVideo();
    return 0;
}
