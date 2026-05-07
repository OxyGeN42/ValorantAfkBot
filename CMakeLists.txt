cmake_minimum_required(VERSION 3.18)
project(ValorantAfkBot LANGUAGES CXX)

# C++17 standardi
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Release modunda daha hizli calisir
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# ========================================
# Bagimliliklari bul
# ========================================

# OpenCV
find_package(OpenCV REQUIRED)
message(STATUS "OpenCV version: ${OpenCV_VERSION}")
message(STATUS "OpenCV include dirs: ${OpenCV_INCLUDE_DIRS}")

# ONNX Runtime
find_package(onnxruntime CONFIG REQUIRED)
message(STATUS "ONNX Runtime found")

# ImGui
find_package(imgui CONFIG REQUIRED)
message(STATUS "ImGui found")

# ========================================
# Kaynak dosyalari
# ========================================
# ... (Kaynak dosyalari ayni kalacak)
set(SOURCES
    src/main.cpp
    src/config.cpp
    src/screen_capture.cpp
    src/ai_detector.cpp
    src/input_controller.cpp
    src/movement.cpp
    src/aim_bot.cpp
    src/bot_engine.cpp
    src/ui.cpp
)

set(HEADERS
    src/config.h
    src/utils.h
    src/screen_capture.h
    src/ai_detector.h
    src/input_controller.h
    src/movement.h
    src/aim_bot.h
    src/bot_engine.h
)

# ========================================
# Exe olustur
# ========================================
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Include path
target_include_directories(${PROJECT_NAME} PRIVATE ${OpenCV_INCLUDE_DIRS} ${CMAKE_CURRENT_SOURCE_DIR}/src)

# ========================================
# Kutuphaneleri bagla (link)
# ========================================
target_link_libraries(${PROJECT_NAME} PRIVATE
    # OpenCV
    ${OpenCV_LIBS}

    # ONNX Runtime
    onnxruntime::onnxruntime

    # ImGui
    imgui::imgui

    # Windows / DirectX API'leri
    d3d11          # Direct3D 11
    d3dcompiler    # HLSL derleyici (ImGui icin)
    dxgi           # DXGI
    dwmapi         # Window manager (Sefafflik icin)
    user32         # Girdi ve Pencere yönetimi
    gdi32
)

# ========================================
# ONNX Runtime DLL'lerini kopyala
# ========================================
# Derleme sonrasi ONNX Runtime DLL'lerini exe yanina kopyala
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:onnxruntime::onnxruntime> $<TARGET_FILE_DIR:${PROJECT_NAME}>
    COMMAND ${CMAKE_COMMAND} -E echo "Build tamamlandi: $<TARGET_FILE:${PROJECT_NAME}>"
)
