#pragma once
#include "config.h"
#include "input_controller.h"

class Movement {
public:
    Movement(const Config& cfg, InputController& input);
    void Update();
    void RandomMove(); // Yeni eklendi
    
    // Yeni Akilli Fonksiyonlar
    void Jump();
    void RandomTurn();
    void EscapeStuck();
    void StopAll();

private:
    Config config;
    InputController& inputController;
    long lastMoveTime = 0;
};
