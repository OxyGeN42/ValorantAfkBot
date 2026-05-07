#include "screen_capture.h"
#include "utils.h"

ScreenCapture::ScreenCapture(const Config& cfg) : config(cfg) {}

ScreenCapture::~ScreenCapture() {
    Release();
}

bool ScreenCapture::Initialize() {
    HRESULT hr;

    // 1. D3D11 Device oluştur
    D3D_FEATURE_LEVEL featureLevel;
    hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &d3dDevice, &featureLevel, &d3dContext);
    if (FAILED(hr)) {
        Logger::Error("D3D11 Device olusturulamadi.");
        return false;
    }

    // 2. DXGI Arayüzlerine eriş
    IDXGIDevice* dxgiDevice = nullptr;
    hr = d3dDevice->QueryInterface(__uuidof(IDXGIDevice), (void**)&dxgiDevice);
    
    IDXGIAdapter* dxgiAdapter = nullptr;
    hr = dxgiDevice->GetParent(__uuidof(IDXGIAdapter), (void**)&dxgiAdapter);
    
    IDXGIOutput* dxgiOutput = nullptr;
    hr = dxgiAdapter->EnumOutputs(config.monitorIndex, &dxgiOutput);
    
    IDXGIOutput1* dxgiOutput1 = nullptr;
    hr = dxgiOutput->QueryInterface(__uuidof(IDXGIOutput1), (void**)&dxgiOutput1);

    // 3. Desktop Duplication oluştur
    hr = dxgiOutput1->DuplicateOutput(d3dDevice, &deskDupl);
    
    dxgiDevice->Release();
    dxgiAdapter->Release();
    dxgiOutput->Release();
    dxgiOutput1->Release();

    if (FAILED(hr)) {
        Logger::Error("Desktop Duplication baslatilamadi. Oyun tam ekran pencerede olmali.");
        return false;
    }

    // 4. Staging Texture (CPU'nun okuyabileceği ara doku) oluştur
    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = config.screenWidth;
    desc.Height = config.screenHeight;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_STAGING;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;

    hr = d3dDevice->CreateTexture2D(&desc, nullptr, &stagingTex);
    if (FAILED(hr)) return false;

    initialized = true;
    Logger::Info("Ekran yakalama basariyla baslatildi.");
    return true;
}

bool ScreenCapture::CaptureFrame(cv::Mat& outFrame) {
    if (!initialized) {
        // Otomatik kurtarma (Recovery) denemesi
        if (!Initialize()) return false;
    }

    IDXGIResource* desktopResource = nullptr;
    DXGI_OUTDUPL_FRAME_INFO frameInfo;
    HRESULT hr = deskDupl->AcquireNextFrame(100, &frameInfo, &desktopResource);

    if (FAILED(hr)) {
        if (hr == DXGI_ERROR_ACCESS_LOST) {
            Logger::Error("DXGI Cihaz baglantisi koptu. Yeniden baslatilacak...");
            Release(); // Sonraki karede Initialize() cagiracak
        }
        return false;
    }

    ID3D11Texture2D* desktopTex = nullptr;
    hr = desktopResource->QueryInterface(__uuidof(ID3D11Texture2D), (void**)&desktopTex);
    
    if (SUCCEEDED(hr)) {
        // GPU'dan Staging Tex'e kopyala
        d3dContext->CopyResource(stagingTex, desktopTex);
        
        // CPU erişimi için kilitle (Map)
        D3D11_MAPPED_SUBRESOURCE mapped;
        hr = d3dContext->Map(stagingTex, 0, D3D11_MAP_READ, 0, &mapped);
        
        if (SUCCEEDED(hr)) {
            // OpenCV Mat oluştur (BGRA formatında)
            cv::Mat frame(config.screenHeight, config.screenWidth, CV_8UC4, mapped.pData, mapped.RowPitch);
            
            // RGB'ye dönüştür ve kopyala (AI için BGRA -> BGR)
            cv::cvtColor(frame, outFrame, cv::COLOR_BGRA2BGR);
            
            d3dContext->Unmap(stagingTex, 0);
        }
        desktopTex->Release();
    }

    desktopResource->Release();
    deskDupl->ReleaseFrame();

    return SUCCEEDED(hr);
}

void ScreenCapture::Release() {
    if (stagingTex) stagingTex->Release();
    if (deskDupl) deskDupl->Release();
    if (d3dContext) d3dContext->Release();
    if (d3dDevice) d3dDevice->Release();
    initialized = false;
}
