#include "input_controller.h"
#include <thread>
#include <chrono>

// ============================================================
// VANGUARD ANTI-CHEAT NOTU:
// SendInput (ScanCode ile bile olsa) Vanguard tarafindan kernel 
// seviyesinde engellenir. Bu kodlar Windows masaustunde calisir,
// ancak Valorant icinde calismaz.
// Valorant'ta tam otomatik bir bot yapmak icin bu sinifi
// Arduino + USB Host Shield ile Seri Haberlesme yapacak sekilde
// degistirmeniz gerekmektedir. 
// (Ornegin: Serial.print("M:10,20\n") gibi)
// ============================================================

InputController::InputController(const Config& cfg) : config(cfg) {}

void InputController::MoveMouse(int dx, int dy) {
    if (dx == 0 && dy == 0) return;
    
    // YAZILIMSAL (Masaustu Testleri Icin)
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_MOVE; // Goreceli hareket (relative) - Oyunlar icin dogru
    input.mi.dx = (LONG)dx;
    input.mi.dy = (LONG)dy;
    input.mi.time = 0;
    input.mi.dwExtraInfo = 0;
    SendInput(1, &input, sizeof(INPUT));

    // DONANIMSAL (Arduino Icin Onerilen Yontem)
    // char cmd[64];
    // sprintf(cmd, "M:%d,%d\n", dx, dy);
    // serialPort.Write(cmd); 
}

void InputController::Click() {
    INPUT inputs[2] = {0};
    inputs[0].type = INPUT_MOUSE;
    inputs[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    inputs[1].type = INPUT_MOUSE;
    inputs[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;
    SendInput(2, inputs, sizeof(INPUT));
}

void InputController::PressKey(WORD key) {
    // YAZILIMSAL (Masaustu Testleri Icin)
    INPUT input = {0};
    UINT scanCode = MapVirtualKey(key, MAPVK_VK_TO_VSC);

    // Tuşa BAS
    input.type = INPUT_KEYBOARD;
    input.ki.wScan = scanCode;
    input.ki.dwFlags = KEYEVENTF_SCANCODE;
    SendInput(1, &input, sizeof(INPUT));

    // Çok kısa bekle (İnsansı basış süresi)
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    // Tuşu BIRAK
    input.ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;
    SendInput(1, &input, sizeof(INPUT));

    // DONANIMSAL (Arduino Icin Onerilen Yontem)
    // char cmd[64];
    // sprintf(cmd, "K:%c\n", (char)key);
    // serialPort.Write(cmd);
}
