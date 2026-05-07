#pragma once
#include <windows.h>
#include "config.h"

class InputController {
public:
    InputController(const Config& cfg);
    
    // Bağıl hareket (Göreceli)
    void MoveMouse(int dx, int dy);
    
    // Ateş etme
    void Click();
    void PressKey(WORD key);

private:
    Config config;
};
