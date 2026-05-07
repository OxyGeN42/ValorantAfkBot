#include "ai_detector.h"
#include "utils.h"
#include <numeric>

AIDetector::AIDetector(const Config& cfg) : config(cfg) {
    sessionOptions.SetIntraOpNumThreads(1);
    sessionOptions.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_ALL);
    
    // GPU desteği varsa ekle (Opsiyonel)
    // Ort::ThrowOnError(OrtSessionOptionsAppendExecutionProvider_CUDA(sessionOptions, 0));
}

AIDetector::~AIDetector() {}

bool AIDetector::Initialize(const std::string& modelPath) {
    try {
        session = std::make_unique<Ort::Session>(env, std::wstring(modelPath.begin(), modelPath.end()).c_str(), sessionOptions);
        
        Ort::AllocatorWithDefaultOptions allocator;
        
        // Giriş ve çıkış adlarını al
        auto inputName = session->GetInputNameAllocated(0, allocator);
        inputNames.push_back(strdup(inputName.get()));
        
        auto outputName = session->GetOutputNameAllocated(0, allocator);
        outputNames.push_back(strdup(outputName.get()));

        Logger::Info("AI Modeli basariyla yuklendi: " + modelPath);
        return true;
    } catch (const Ort::Exception& e) {
        Logger::Error("AI Modeli yuklenemedi: " + std::string(e.what()));
        return false;
    }
}

cv::Mat AIDetector::Preprocess(const cv::Mat& frame) {
    cv::Mat blob;
    cv::Size targetSize(inputWidth, inputHeight);
    cv::resize(frame, blob, targetSize);
    
    // Normalizasyon: 0-255 -> 0-1
    blob.convertTo(blob, CV_32FC3, 1.0f / 255.0f);
    return blob;
}

std::vector<Detection> AIDetector::Detect(const cv::Mat& frame) {
    if (!session) return {};

    cv::Mat processed = Preprocess(frame);
    
    // Tensor oluştur (NCHW formatı için transpoze gerekebilir, ama YOLOv8 genellikle HWC beklerse bile blobFromImage kullanılır)
    // Burada manuel tensor oluşturuyoruz (1, 3, 640, 640)
    std::vector<int64_t> inputShape = {1, 3, inputHeight, inputWidth};
    
    // OpenCV'den NCHW'ye dönüştür
    cv::Mat blob = cv::dnn::blobFromImage(frame, 1.0/255.0, cv::Size(inputWidth, inputHeight), cv::Scalar(), true, false);

    auto memoryInfo = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
    Ort::Value inputTensor = Ort::Value::CreateTensor<float>(
        memoryInfo, (float*)blob.data, blob.total() * sizeof(float) / sizeof(float), inputShape.data(), inputShape.size());

    auto outputTensors = session->Run(Ort::RunOptions{nullptr}, inputNames.data(), &inputTensor, 1, outputNames.data(), 1);
    
    float* floatArr = outputTensors.front().GetTensorMutableData<float>();
    auto shape = outputTensors.front().GetTensorTypeAndShapeInfo().GetShape();
    
    // Çıkış formatı [1, classes+4, 8400]
    return Postprocess(std::vector<float>(floatArr, floatArr + std::accumulate(shape.begin(), shape.end(), 1, std::multiplies<int64_t>())), frame.size());
}

std::vector<Detection> AIDetector::Postprocess(const std::vector<float>& outputData, const cv::Size& originalSize) {
    std::vector<Detection> detections;
    
    // Basit bir YOLOv8 postprocess mantığı (Basitleştirilmiş)
    // Not: Gerçek uygulamada NMS (Non-Maximum Suppression) gereklidir.
    
    int rows = 8400; // YOLOv8 default anchors
    int dimensions = outputData.size() / rows; 

    for (int i = 0; i < rows; ++i) {
        float maxConf = 0;
        int classId = -1;

        // Sınıf skorlarını kontrol et (4. indeksten sonrası sınıf skorlarıdır)
        for (int j = 4; j < dimensions; ++j) {
            float conf = outputData[j * rows + i];
            if (conf > maxConf) {
                maxConf = conf;
                classId = j - 4;
            }
        }

        if (maxConf > config.confidenceThreshold) {
            float x = outputData[0 * rows + i];
            float y = outputData[1 * rows + i];
            float w = outputData[2 * rows + i];
            float h = outputData[3 * rows + i];

            // Koordinatları orijinal resme ölçekle
            float scaleX = (float)originalSize.width / inputWidth;
            float scaleY = (float)originalSize.height / inputHeight;

            int left = (int)((x - 0.5 * w) * scaleX);
            int top = (int)((y - 0.5 * h) * scaleY);
            int width = (int)(w * scaleX);
            int height = (int)(h * scaleY);

            detections.push_back({cv::Rect(left, top, width, height), maxConf, classId});
        }
    }

    // NMS (OpenCV helper kullanılabilir)
    std::vector<cv::Rect> boxes;
    std::vector<float> confs;
    for(auto& d : detections) {
        boxes.push_back(d.box);
        confs.push_back(d.confidence);
    }
    
    std::vector<int> indices;
    cv::dnn::NMSBoxes(boxes, confs, config.confidenceThreshold, 0.45f, indices);
    
    std::vector<Detection> result;
    for(int idx : indices) {
        result.push_back(detections[idx]);
    }

    return result;
}
