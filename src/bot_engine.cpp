#include "bot_engine.h"
#include <iostream>
#include <chrono>

BotEngine::BotEngine(Config& cfg) 
    : config(cfg), 
      input(cfg),
      capture(cfg),
      detector(cfg),
      aimBot(cfg, input),
      movementHandler(cfg, input),
      isRunning(false), 
      threadRunning(true) 
{
    // Thread'i kurucu içinde değil, Start'ta veya ayrı başlatacağız
}

BotEngine::~BotEngine() {
    threadRunning = false;
    if (workerThread.joinable()) workerThread.join();
}

bool BotEngine::Initialize() {
    if (!capture.Initialize()) {
        printf("[ERROR] Ekran yakalama baslatilamadi!\n");
        return false;
    }
    if (!detector.Initialize(config.modelPath)) {
        printf("[ERROR] AI Modeli yuklenemedi: %s\n", config.modelPath.c_str());
        return false;
    }
    
    // Döngü thread'ini başlat (Eğer zaten çalışıyorsa tekrar başlatma)
    if (!workerThread.joinable()) {
        threadRunning = true;
        workerThread = std::thread(&BotEngine::Loop, this);
    }
    
    printf("[INFO] Bot Engine tum bilesenlerle basariyla baslatildi.\n");
    return true;
}

void BotEngine::Start() { 
    isRunning = true; 
    printf("[INFO] Bot aktif edildi! Dusman araniyor...\n");
}

void BotEngine::Stop() { 
    isRunning = false; 
    printf("[INFO] Bot durduruldu.\n");
}

void BotEngine::Loop() {
    cv::Mat frame, prevFrame;
    printf("[DEBUG] Bot Dongusu (Loop) baslatildi ve calisiyor...\n");
    
    while (threadRunning) {
        // Her 3 saniyede bir "Hayattayim" de
        static auto lastAliveLog = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - lastAliveLog).count() > 3) {
            printf("[DEBUG] Bot Dongusu Hayatta... (isRunning: %s)\n", isRunning ? "EVET" : "HAYIR");
            lastAliveLog = std::chrono::steady_clock::now();
        }

        if (!isRunning) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }

        if (capture.CaptureFrame(frame)) {
            static bool savedOnce = false;
            if (!savedOnce) {
                cv::imwrite("debug_shot.jpg", frame);
                printf("[INFO] Ilk ekran görüntüsü kaydedildi: debug_shot.jpg\n");
                savedOnce = true;
            }

            auto results = detector.Detect(frame);
            
            if (!results.empty()) {
                printf("[DEBUG] Dusman algilandi! Hedef sayisi: %zu\n", results.size());
                aimBot.Process(results);
            } else {
                // Rastgele Hareket (Anti-AFK)
                static auto lastMoveTime = std::chrono::steady_clock::now();
                auto currentTime = std::chrono::steady_clock::now();
                
                auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - lastMoveTime).count();
                if (elapsed > config.moveIntervalMs) {
                    if (config.afkMoveEnabled) {
                        printf("[INFO] Anti-AFK: %d ms gecti, hareket ediliyor...\n", (int)elapsed);
                        movementHandler.RandomMove();
                    }
                    lastMoveTime = currentTime;
                }

                // Engel/Takilma kontrolü
                if (!prevFrame.empty()) {
                    cv::Mat diff;
                    cv::absdiff(frame, prevFrame, diff);
                    cv::cvtColor(diff, diff, cv::COLOR_BGR2GRAY);
                    double movement = cv::mean(diff)[0];

                    if (movement < 0.2) { 
                        printf("[INFO] Engel algilandi, ziplaniyor...\n");
                        movementHandler.Jump();
                    }
                }
            }
            frame.copyTo(prevFrame);
        } else {
            // Ekran yakalama başarısızsa saniyede bir hata bas
            static auto lastErrorTime = std::chrono::steady_clock::now();
            if (std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - lastErrorTime).count() > 1) {
                printf("[WARNING] Ekran yakalanamiyor! Monitor Secimi: %d\n", config.monitorIndex);
                lastErrorTime = std::chrono::steady_clock::now();
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}
