#pragma once

#include <iostream>
#include <chrono>
#include <string>
#include <vector>
#include <cmath>

// ============================================================
// LOGLAMA SİSTEMİ
// ============================================================
namespace Logger {
    inline void Log(const std::string& level, const std::string& message) {
        auto now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::cout << "[" << level << "] " << message << std::endl;
    }

    inline void Info(const std::string& message)  { Log("INFO", message); }
    inline void Error(const std::string& message) { Log("ERROR", message); }
    inline void Debug(const std::string& message) { Log("DEBUG", message); }
}

// ============================================================
// FPS HESAPLAYICI
// ============================================================
class FPSCounter {
private:
    int frames = 0;
    double fps = 0;
    std::chrono::time_point<std::chrono::steady_clock> lastTime;

public:
    FPSCounter() : lastTime(std::chrono::steady_clock::now()) {}

    void Tick() {
        frames++;
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed = now - lastTime;

        if (elapsed.count() >= 1.0) {
            fps = frames / elapsed.count();
            frames = 0;
            lastTime = now;
        }
    }

    double GetFPS() const { return fps; }
};

// ============================================================
// BÉZIER MATEMATİĞİ (İnsansı Mouse Hareketi İçin)
// ============================================================
struct Point { float x, y; };

namespace MathUtils {
    // Kübik Bézier noktası hesaplama
    inline Point GetBezierPoint(float t, Point p0, Point p1, Point p2, Point p3) {
        float u = 1 - t;
        float tt = t * t;
        float uu = u * u;
        float uuu = uu * u;
        float ttt = tt * t;

        Point p;
        p.x = uuu * p0.x + 3 * uu * t * p1.x + 3 * u * tt * p2.x + ttt * p3.x;
        p.y = uuu * p0.y + 3 * uu * t * p1.y + 3 * u * tt * p2.y + ttt * p3.y;
        return p;
    }
}
