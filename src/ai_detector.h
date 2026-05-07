#pragma once
#include <opencv2/opencv.hpp>
#include <onnxruntime_cxx_api.h>
#include <vector>
#include <string>
#include "config.h"

struct Detection {
    cv::Rect box;
    float confidence;
    int classId;
};

class AIDetector {
public:
    AIDetector(const Config& cfg);
    ~AIDetector();

    bool Initialize(const std::string& modelPath);
    std::vector<Detection> Detect(const cv::Mat& frame);

private:
    Config config;
    
    // ONNX Runtime nesneleri
    Ort::Env env{ORT_LOGGING_LEVEL_WARNING, "YOLOv8_Inference"};
    Ort::SessionOptions sessionOptions;
    std::unique_ptr<Ort::Session> session;

    std::vector<const char*> inputNames;
    std::vector<const char*> outputNames;

    // Model giriş parametreleri
    const int inputWidth = 640;
    const int inputHeight = 640;

    cv::Mat Preprocess(const cv::Mat& frame);
    std::vector<Detection> Postprocess(const std::vector<float>& outputData, const cv::Size& originalSize);
};
