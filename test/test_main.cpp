#include <gtest/gtest.h>
#include "MyOpenCV.hpp"
#include "ProcessedVideo.hpp"
#include "ProcessingMethods.hpp"
#include "TestingMetods.hpp"
#include "FrameParametres.hpp"

class ProcessingMethodsTest : public ::testing::Test {
protected:
    cv::Mat testFrame;
    void SetUp() override {
        testFrame = cv::Mat(480, 640, CV_8UC3, cv::Scalar(100, 150, 200));
    }
};

TEST_F(ProcessingMethodsTest, BilateralFilter) {
    cv::Mat res = ProcessingMethods::bilateralprocessFrame(testFrame);
    EXPECT_FALSE(res.empty());
    EXPECT_EQ(res.size(), testFrame.size());
}

TEST_F(ProcessingMethodsTest, GaussFilter) {
    cv::Mat res = ProcessingMethods::GaussprocessFrame(testFrame);
    EXPECT_FALSE(res.empty());
    EXPECT_EQ(res.size(), testFrame.size());
}

TEST_F(ProcessingMethodsTest, MedianFilter) {
    cv::Mat res = ProcessingMethods::MedianprocessFrame(testFrame);
    EXPECT_FALSE(res.empty());
    EXPECT_EQ(res.size(), testFrame.size());
}

TEST_F(ProcessingMethodsTest, FastNlMeansFilter) {
    cv::Mat res = ProcessingMethods::fastNlprocessFrame(testFrame);
    EXPECT_FALSE(res.empty());
    EXPECT_EQ(res.size(), testFrame.size());
}

class TestingMetodsTest : public ::testing::Test {
protected:
    ProcessedVideo videoObj;
    cv::Mat testFrame;
    void SetUp() override {
        testFrame = cv::Mat(480, 640, CV_8UC3, cv::Scalar(50, 100, 150));
    }
};

void checkSingleFrame(const ProcessedVideo& obj, const std::string& expectedType) {
    ASSERT_EQ(obj.getFrameCount(), 1);
    const auto& frames = obj.getFrames();
    EXPECT_FALSE(frames[0].original.empty());
    EXPECT_FALSE(frames[0].processed.empty());
    EXPECT_EQ(obj.getProcessType(), expectedType);
}

TEST_F(TestingMetodsTest, RollingGuidance) {
    TestingMetods::rollingGuidanceProcessFrame(&videoObj, testFrame);
    checkSingleFrame(videoObj, "Rolling Guidance");
}

TEST_F(TestingMetodsTest, WeightedMedian) {
    TestingMetods::weightedMedianFilterFrame(&videoObj, testFrame);
    checkSingleFrame(videoObj, "Weighted Median");
}

TEST_F(TestingMetodsTest, NiBlackThreshold) {
    TestingMetods::niBlackThresholdFrame(&videoObj, testFrame);
    checkSingleFrame(videoObj, "Black Threshold");
}

TEST_F(TestingMetodsTest, AnisotropicDiffusion) {
    TestingMetods::anisotropicDiffusionFrame(&videoObj, testFrame);
    checkSingleFrame(videoObj, "Anisotropic Diffusion");
}

TEST_F(TestingMetodsTest, BilateralSharp) {
    TestingMetods::bilateralSharpprocessFrame(&videoObj, testFrame);
    checkSingleFrame(videoObj, "bilateral_sharpened");
}

TEST_F(TestingMetodsTest, GrayGauss) {
    TestingMetods::GrayGaussprocessFrame(&videoObj, testFrame);
    ASSERT_EQ(videoObj.getFrameCount(), 1);
    EXPECT_EQ(videoObj.getFrames()[0].processed.channels(), 1);
    EXPECT_EQ(videoObj.getProcessType(), "Grey + Gaussian");
}

TEST_F(TestingMetodsTest, Gauss) {
    TestingMetods::GaussprocessFrame(&videoObj, testFrame);
    checkSingleFrame(videoObj, "Gaussian");
}

TEST(FrameParametresTest, DefaultConstructor) {
    FrameParametres params;
    EXPECT_GT(params.getWidth(), 0);
    EXPECT_GT(params.getHeight(), 0);
}

TEST(FrameParametresTest, SetPosCalculations) {
    FrameParametres params;
    auto [sw, sh] = params.getScreenResolution();
    EXPECT_EQ(params.getHeight(), static_cast<int>(sh));
    EXPECT_EQ(params.getWidth(),  static_cast<int>(sw / 2.0));
}

TEST(ProcessedVideoTest, ProcessChunkWithoutGUI) {
    std::string tmpVideo = "temp_test_video.avi";
    cv::VideoWriter writer(tmpVideo, cv::VideoWriter::fourcc('M','J','P','G'), 25, cv::Size(640,480));
    cv::Mat frame(480, 640, CV_8UC3, cv::Scalar(0,0,255));
    for(int i=0;i<5;++i) writer.write(frame);
    writer.release();

    ProcessedVideo obj;
    auto simpleFilter = [](ProcessedVideo* obj, cv::Mat frm) {
        VideoFrame vf;
        vf.original = frm.clone();
        vf.processed = frm.clone();
        obj->addFrame(vf);
        obj->setProcessType("test_copy");
    };

    obj.processChunk(tmpVideo, simpleFilter);
    EXPECT_EQ(obj.getFrameCount(), 5);
    EXPECT_EQ(obj.getProcessType(), "test_copy");

    std::remove(tmpVideo.c_str());
}