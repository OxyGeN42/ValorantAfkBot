// ============================================================
// config.cpp - Ayar Fonksiyonlari
// ============================================================
#include "config.h"
#include <iostream>

// Varsayilan ayarlarla Config olustur
// Struct'in varsayilan degerleri zaten config.h'de tanimli,
// bu fonksiyon sadece bir Config nesnesi dondurur.
Config loadDefaultConfig() {
    Config config;
    // Ileride buraya dosyadan okuma (JSON/INI) eklenebilir
    return config;
}

// Ayarlari konsola yazdir
void printConfig(const Config& config) {
    std::cout << "========================================\n";
    std::cout << "  VALORANT AFK BOT - AYARLAR\n";
    std::cout << "========================================\n";
    std::cout << "  Ekran       : " << config.screenWidth << "x" << config.screenHeight << "\n";
    std::cout << "  Model       : " << config.modelPath << "\n";
    std::cout << "  GPU         : " << (config.useGPU ? "EVET (CUDA)" : "HAYIR (CPU)") << "\n";
    std::cout << "  Confidence  : " << config.confidenceThreshold << "\n";
    std::cout << "  Aim Smooth  : " << config.aimSmoothing << "\n";
    std::cout << "  Debug       : " << (config.debugMode ? "EVET" : "HAYIR") << "\n";
    std::cout << "  Hotkey      : F6\n";
    std::cout << "========================================\n";
}
