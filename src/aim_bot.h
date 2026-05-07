#pragma once
#include <vector>
#include "ai_detector.h"
#include "input_controller.h"
#include "config.h"

class AimBot {
public:
    AimBot(const Config& cfg, InputController& input);

    void Process(const std::vector<Detection>& detections);

private:
    Config config;
    InputController& inputController;

    Detection* GetBestTarget(const std::vector<Detection>& detections);
};
