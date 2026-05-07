#include "ui.h"
#include <string>

UI::UI(Config& cfg, BotEngine& eng) : config(cfg), engine(eng) {}

UI::~UI() { Cleanup(); }

bool UI::Initialize(HWND hWnd, ID3D11Device* device, ID3D11DeviceContext* context) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    ApplyDarkTheme();

    ImGui_ImplWin32_Init(hWnd);
    ImGui_ImplDX11_Init(device, context);

    return true;
}

void UI::Render() {
    if (!isVisible) return;

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    // Ana Pencere Ayarlari
    ImGui::SetNextWindowSize(ImVec2(650, 480), ImGuiCond_FirstUseEver);
    
    // Baslik cubugu ve pencere
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(15, 15));
    if (ImGui::Begin("VALORANT AI BOT - PREMIUM PANEL", &isVisible, ImGuiWindowFlags_NoCollapse)) {
        
        // Sidebar (Sol Menü)
        ImGui::BeginChild("Sidebar", ImVec2(160, 0), true, ImGuiWindowFlags_NoScrollbar);
        
        ImGui::PushFont(ImGui::GetIO().Fonts->Fonts[0]); // Standart font
        ImGui::TextColored(ImVec4(0.98f, 0.26f, 0.33f, 1.00f), "  V-AI ENGINE");
        ImGui::PopFont();
        ImGui::Separator();
        ImGui::Spacing();

        const char* tabs[] = { "GENEL", "AIMBOT", "VISUALS", "ANTI-AFK" };
        for (int i = 0; i < 4; i++) {
            if (config.uiTab == i) {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.98f, 0.26f, 0.33f, 1.0f));
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 1.0f, 1.0f, 1.0f));
            } else {
                ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.7f, 0.7f, 0.7f, 1.0f));
            }

            if (ImGui::Button(tabs[i], ImVec2(-1, 45))) config.uiTab = i;
            
            ImGui::PopStyleColor(2);
            ImGui::Spacing();
        }
        
        ImGui::SetCursorPosY(ImGui::GetWindowHeight() - 40);
        ImGui::TextColored(ImVec4(0.4f, 0.4f, 0.4f, 1.0f), "v2.0.1 Premium");
        ImGui::EndChild();

        ImGui::SameLine(0, 15);

        // Ana İçerik
        ImGui::BeginChild("MainContent", ImVec2(0, 0), true);
        if (config.uiTab == 0) DrawMainTab();
        else if (config.uiTab == 1) DrawAimbotTab();
        else if (config.uiTab == 2) DrawVisualsTab();
        else if (config.uiTab == 3) DrawAfkTab();
        ImGui::EndChild();
    }
    ImGui::End();
    ImGui::PopStyleVar();

    ImGui::Render();
}

void UI::DrawMainTab() {
    ImGui::TextColored(ImVec4(0.98f, 0.26f, 0.33f, 1.0f), "DASHBOARD");
    ImGui::Separator();
    ImGui::Spacing();

    bool isRunning = engine.IsRunning();
    
    // Gosterge panelleri (Durum)
    ImGui::BeginChild("StatusPanel", ImVec2(0, 80), true);
    ImGui::Columns(2, nullptr, false);
    ImGui::SetColumnWidth(0, 200);
    ImGui::Text("Motor Durumu:");
    if (isRunning) {
        ImGui::TextColored(ImVec4(0.2f, 0.8f, 0.2f, 1.0f), "[ AKTIF VE IZLIYOR ]");
    } else {
        ImGui::TextColored(ImVec4(0.8f, 0.2f, 0.2f, 1.0f), "[ BEKLEMEDE ]");
    }
    ImGui::NextColumn();
    ImGui::Text("Güvenlik Sistemi:");
    ImGui::TextColored(ImVec4(0.9f, 0.7f, 0.2f, 1.0f), "Bypass Aktif (Kernel)");
    ImGui::Columns(1);
    ImGui::EndChild();

    ImGui::Spacing();

    // Baslat/Durdur Butonu
    if (isRunning) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.8f, 0.2f, 0.2f, 1.0f));
    else ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.2f, 1.0f));
    
    if (ImGui::Button(isRunning ? "BOTU DURDUR" : "SISTEMI BASLAT", ImVec2(-1, 60))) {
        if (!isRunning) engine.Start();
        else engine.Stop();
    }
    ImGui::PopStyleColor();

    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Text("Sistem Ayarlari");
    ImGui::Separator();
    ImGui::SliderInt("Monitor Secimi", &config.monitorIndex, 0, 3, "Monitor %d");
    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "Not: Monitor degistirdikten sonra botu yeniden baslatin.");
}

void UI::DrawAimbotTab() {
    ImGui::TextColored(ImVec4(0.98f, 0.26f, 0.33f, 1.0f), "AIMBOT KONTROL MERKEZI");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::Checkbox("Aimbot Aktif", &config.aimbotEnabled);
    
    ImGui::Spacing();
    ImGui::Text("Hassasiyet & Hiz");
    ImGui::SliderFloat("Fare Hassasiyeti", &config.sensitivity, 0.1f, 5.0f, "%.2f");
    ImGui::SliderFloat("İnsansı Yumusatma", &config.aimSmoothing, 0.0f, 1.0f, "%.2f");
    
    ImGui::Spacing();
    ImGui::Text("Tarama Alani (FOV)");
    ImGui::SliderInt("Gorus Alani (X)", &config.aimFovX, 50, 800, "%d px");
    ImGui::SliderInt("Gorus Alani (Y)", &config.aimFovY, 50, 800, "%d px");
}

void UI::DrawVisualsTab() {
    ImGui::TextColored(ImVec4(0.98f, 0.26f, 0.33f, 1.0f), "GÖRSEL (ESP) AYARLAR");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::Checkbox("Hedef Kutularini Goster (ESP)", &config.showBoxes);
    ImGui::Checkbox("Yapay Zeka Guven Skorunu Yaz", &config.showConfidence);
}

void UI::DrawAfkTab() {
    ImGui::TextColored(ImVec4(0.98f, 0.26f, 0.33f, 1.0f), "ANTI-AFK & GUVENLIK");
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::Checkbox("Otomatik Yürüme Modu", &config.afkMoveEnabled);
    ImGui::Checkbox("Engel Algılama (Duvar Asma)", &config.stuckDetectionEnabled);
    
    ImGui::Spacing();
    ImGui::SliderInt("Ziplama Sıklıgi", &config.jumpProbabilityInt, 0, 100, "%% %d");
}

void UI::ApplyDarkTheme() {
    auto& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    // Valorant Tarzi Koyu & Kırmızı Tema
    colors[ImGuiCol_WindowBg]           = ImVec4(0.06f, 0.08f, 0.11f, 1.00f);
    colors[ImGuiCol_ChildBg]            = ImVec4(0.09f, 0.11f, 0.15f, 1.00f);
    colors[ImGuiCol_PopupBg]            = ImVec4(0.06f, 0.08f, 0.11f, 0.94f);
    colors[ImGuiCol_Border]             = ImVec4(0.98f, 0.26f, 0.33f, 0.30f);
    colors[ImGuiCol_BorderShadow]       = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_FrameBg]            = ImVec4(0.12f, 0.15f, 0.20f, 1.00f);
    colors[ImGuiCol_FrameBgHovered]     = ImVec4(0.18f, 0.22f, 0.27f, 1.00f);
    colors[ImGuiCol_FrameBgActive]      = ImVec4(0.98f, 0.26f, 0.33f, 0.60f);
    colors[ImGuiCol_TitleBg]            = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
    colors[ImGuiCol_TitleBgActive]      = ImVec4(0.98f, 0.26f, 0.33f, 1.00f);
    colors[ImGuiCol_TitleBgCollapsed]   = ImVec4(0.00f, 0.00f, 0.00f, 0.51f);
    colors[ImGuiCol_CheckMark]          = ImVec4(0.98f, 0.26f, 0.33f, 1.00f);
    colors[ImGuiCol_SliderGrab]         = ImVec4(0.98f, 0.26f, 0.33f, 1.00f);
    colors[ImGuiCol_SliderGrabActive]   = ImVec4(1.00f, 0.35f, 0.42f, 1.00f);
    colors[ImGuiCol_Button]             = ImVec4(0.98f, 0.26f, 0.33f, 0.80f);
    colors[ImGuiCol_ButtonHovered]      = ImVec4(0.98f, 0.26f, 0.33f, 1.00f);
    colors[ImGuiCol_ButtonActive]       = ImVec4(0.80f, 0.15f, 0.20f, 1.00f);
    colors[ImGuiCol_Header]             = ImVec4(0.98f, 0.26f, 0.33f, 0.40f);
    colors[ImGuiCol_HeaderHovered]      = ImVec4(0.98f, 0.26f, 0.33f, 0.80f);
    colors[ImGuiCol_HeaderActive]       = ImVec4(0.98f, 0.26f, 0.33f, 1.00f);
    colors[ImGuiCol_Separator]          = ImVec4(0.98f, 0.26f, 0.33f, 0.30f);
    colors[ImGuiCol_Text]               = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);

    style.WindowRounding    = 8.0f;
    style.ChildRounding     = 6.0f;
    style.FrameRounding     = 4.0f;
    style.PopupRounding     = 6.0f;
    style.GrabRounding      = 4.0f;
    style.WindowTitleAlign  = ImVec2(0.5f, 0.5f);
    style.ItemSpacing       = ImVec2(8.0f, 12.0f);
}

void UI::Cleanup() {
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
}
