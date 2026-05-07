#pragma once

#include <windows.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <opencv2/opencv.hpp>
#include "config.h"

class ScreenCapture {
private:
    ID3D11Device*           d3dDevice = nullptr;
    ID3D11DeviceContext*    d3dContext = nullptr;
    IDXGIOutputDuplication* deskDupl = nullptr;
    ID3D11Texture2D*        stagingTex = nullptr;
    
    Config config;
    bool initialized = false;

public:
    ScreenCapture(const Config& cfg);
    ~ScreenCapture();

    bool Initialize();
    bool CaptureFrame(cv::Mat& outFrame);
    void Release();
};
