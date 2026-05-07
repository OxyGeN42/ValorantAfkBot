#include "aim_bot.h"
#include "utils.h"
#include <cmath>

AimBot::AimBot(const Config& cfg, InputController& input) 
    : config(cfg), inputController(input) {}

void AimBot::Process(const std::vector<Detection>& detections) {
    if (detections.empty()) return;

    Detection* bestTarget = GetBestTarget(detections);
    if (!bestTarget) return;

    // Hedefin merkezi (Kafa hizası için biraz yukarı)
    int targetX = bestTarget->box.x + bestTarget->box.width / 2;
    int targetY = bestTarget->box.y + bestTarget->box.height / 5;

    // Ekran merkezi
    int centerX = config.screenWidth / 2;
    int centerY = config.screenHeight / 2;

    int dx = targetX - centerX;
    int dy = targetY - centerY;

    // Sadece FOV içindeyse hareket et
    if (std::abs(dx) < config.aimFovX && std::abs(dy) < config.aimFovY) {
        // YUMUSATMA (Smoothing)
        // Hedefe anında gitmek yerine, mesafenin belli bir kısmını git (örneğin %40)
        float smoothing = 0.4f; 
        int moveX = (int)(dx * smoothing);
        int moveY = (int)(dy * smoothing);

        // Eğer mesafe çok küçükse (1-2 piksel), direkt git (titremeyi önlemek için)
        if (std::abs(dx) > 0 && std::abs(dx) < 2) moveX = dx;
        if (std::abs(dy) > 0 && std::abs(dy) < 2) moveY = dy;

        if (moveX != 0 || moveY != 0) {
            inputController.MoveMouse(moveX, moveY);
        }
    }
}

Detection* AimBot::GetBestTarget(const std::vector<Detection>& detections) {
    Detection* best = nullptr;
    float minDistance = 999999.0f;

    int centerX = config.screenWidth / 2;
    int centerY = config.screenHeight / 2;

    for (auto& det : const_cast<std::vector<Detection>&>(detections)) {
        int tx = det.box.x + det.box.width / 2;
        int ty = det.box.y + det.box.height / 2;

        float dist = std::sqrt(std::pow(tx - centerX, 2) + std::pow(ty - centerY, 2));
        if (dist < minDistance) {
            minDistance = dist;
            best = &det;
        }
    }

    return best;
}
