#include "movement.h"

Movement::Movement(const Config& cfg, InputController& input) 
    : config(cfg), inputController(input) {}

void Movement::Update() {
    // Eski Update mantigi artik RandomMove icinde
}

void Movement::RandomMove() {
    int r = rand() % 100;
    if (r < 30) {
        printf("[INFO] Hareket: ILERI (W)\n");
        inputController.PressKey('W');
    } else if (r < 50) {
        printf("[INFO] Hareket: SOL (A)\n");
        inputController.PressKey('A');
    } else if (r < 70) {
        printf("[INFO] Hareket: SAG (D)\n");
        inputController.PressKey('D');
    } else if (r < 85) {
        printf("[INFO] Hareket: GERI (S)\n");
        inputController.PressKey('S');
    } else {
        printf("[INFO] Hareket: ZIPLAMA\n");
        Jump();
    }
}

void Movement::Jump() {
    inputController.PressKey(0x20); // VK_SPACE
}

void Movement::RandomTurn() {
    int turnAmount = (rand() % 600) + 300; 
    if (rand() % 2 == 0) turnAmount *= -1;
    inputController.MoveMouse(turnAmount, 0);
}

void Movement::EscapeStuck() {
    Jump();
    RandomTurn();
    inputController.PressKey('W'); 
}

void Movement::StopAll() {
    // Gelecekte tus birakma mantigi buraya gelecek
}
