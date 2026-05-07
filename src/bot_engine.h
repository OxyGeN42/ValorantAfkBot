#pragma once
#include "config.h"
#include "screen_capture.h"
#include "ai_detector.h"
#include "aim_bot.h"
#include "movement.h"
#include "input_controller.h"
#include <thread>
#include <atomic>

class BotEngine {
public:
    BotEngine(Config& cfg);
    ~BotEngine();

    bool Initialize();
    void Start();
    void Stop();
    void Loop();

    bool IsRunning() const { return isRunning; }

private:
    Config& config;
    InputController input;      // Diğer sınıfların ihtiyacı olan input
    ScreenCapture capture;
    AIDetector detector;        // Header'daki ismi düzelttik: AIDetector
    AimBot aimBot;
    Movement movementHandler;

    std::atomic<bool> isRunning; 
    std::atomic<bool> threadRunning; 
    std::thread workerThread;
};
