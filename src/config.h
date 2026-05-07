// ============================================================
// config.h - Merkezi Ayar Dosyasi
// ============================================================
// Tum bot ayarlari burada tanimlaniyor.
// Oyun sirasinda degistirmek isteyecegin seyleri buradan ayarla.
// ============================================================
#pragma once

#include <string>

// ============================================================
// Ana ayar yapisi (struct)
// C++'ta struct, birbiriyle iliskili verileri gruplamak icin kullanilir.
// Ornegin: Config config; config.screenWidth = 1920;
// ============================================================
struct Config {
    // ---- Ekran Ayarlari ----
    int screenWidth  = 1920;    // Oyun cozunurlugu genislik
    int screenHeight = 1080;    // Oyun cozunurlugu yukseklik
    int captureX     = 0;       // Yakalama baslangic X (0 = sol ust kose)
    int captureY     = 0;       // Yakalama baslangic Y
    int monitorIndex = 0;       // Hangi monitor (0 = birincil)

    // ---- AI Model Ayarlari ----
    std::string modelPath = "models/yolov8n.onnx";  // ONNX model dosya yolu
    float confidenceThreshold = 0.45f;  // Minimum guven esigi (0.0 - 1.0)
                                         // Dusuk = daha cok tespit ama yanlis alarm
                                         // Yuksek = daha az ama kesin tespit
    float nmsThreshold   = 0.45f;       // Non-Maximum Suppression esigi
    int   inputWidth     = 640;         // Model giris boyutu (genislik)
    int   inputHeight    = 640;         // Model giris boyutu (yukseklik)
    bool  useGPU         = true;        // GPU kullan (RTX 3070 icin true)

    // ---- Nisan (Aim) Ayarlari ----
    float aimSmoothing   = 0.0f;    // Nisan yumusakligi (0.0=aninda, 1.0=cok yavas)
                                     // Dusuk deger = hizli ama robotik
                                     // Yuksek deger = yavas ama insansi
    float headshotOffset = 0.20f;   // Bounding box'un ust %'si hedeflenir (kafa)
    int   aimFovX        = 600;     // Yatay nisan alani (piksel) - bu alan disindaki
    int   aimFovY        = 600;     // Dikey nisan alani (piksel)   hedefler gormezden gelinir

    // ---- Ates Etme Ayarlari ----
    int   fireDelayMs    = 80;      // Atesler arasi minimum bekleme (ms)
    int   burstCount     = 3;       // Bir seferde kac ates (burst fire)
    int   burstDelayMs   = 50;      // Burst icindeki atesler arasi bekleme

    // ---- Hareket Ayarlari ----
    int   moveIntervalMs    = 3000;   // Yon degistirme suresi (ms)
    float moveProbability   = 0.7f;   // Hareket etme olasiligi (0.0-1.0)
    float jumpProbability   = 0.1f;   // Ziplama olasiligi
    float lookAroundSpeed   = 2.0f;   // Rastgele bakis hizi

    // ---- Mouse Hareket Ayarlari ----
    float sensitivity     = 2.0f;   // Mouse hassasiyeti
    int   bezierSteps     = 60;     // Bezier egrisindeki adim sayisi
    int   bezierDelayMs   = 8;      // Her adim arasi bekleme (ms)
    float mouseJitter     = 1.5f;   // Rastgele sapma (piksel) - insansi gorunmek icin

    // ---- Genel Ayarlar ----
    int   targetFPS      = 30;      // Hedef FPS (dongu hizi)
    int   hotkey          = 0x75;    // F6 tusu (VK_F6 = 0x75)
    bool  debugMode       = true;   // Debug modu (tespit penceresi goster)
    bool  showPreview     = true;   // Canli onizleme penceresi

    // ---- UI & Toggle Ayarlari (Yeni) ----
    int   uiTab           = 0;      // Su anki aktif sekme
    bool  aimbotEnabled   = true;   // Aimbot acik/kapali
    bool  afkMoveEnabled  = true;   // Anti-AFK yürüme acik/kapali
    bool  showBoxes       = true;   // ESP kutulari
    bool  showConfidence  = true;   // Yuzde degerleri
    bool  stuckDetectionEnabled = true; // Engel algilama
    int   jumpProbabilityInt = 10;  // Ziplama olasiligi (0-100)
};

// ---- Fonksiyon Bildirimleri (Declarations) ----
// Bu fonksiyonlar config.cpp'de tanimlanacak

// Varsayilan ayarlarla Config olustur
Config loadDefaultConfig();

// Ayarlari konsola yazdir (debug icin)
void printConfig(const Config& config);
