#pragma once
#include <d3d11.h>
#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx11.h>
#include "config.h"
#include "bot_engine.h"

class UI {
public:
    UI(Config& cfg, BotEngine& engine);
    ~UI();

    bool Initialize(HWND hWnd, ID3D11Device* device, ID3D11DeviceContext* context);
    void Render();
    void Cleanup();

    // Menu Durumlari
    bool isVisible = true;

private:
    Config& config;
    BotEngine& engine;
    
    // UI Tasarim Elemanlari
    void DrawMainTab();
    void DrawAimbotTab();
    void DrawVisualsTab();
    void DrawAfkTab();
    
    // Tema Ayarlari
    void ApplyDarkTheme();
};
