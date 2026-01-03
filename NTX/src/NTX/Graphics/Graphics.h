#pragma once
#include "Windows/NTXWin.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <DirectXMath.h>
#include <d2d1_1.h>
#include <d2d1effects.h>
#include <dwrite.h>
#include "Core/Utilities/Color.h"
#include <unordered_map>

template <class T>
using ComPtr = Microsoft::WRL::ComPtr<T>;


class Graphics
{
    friend class Bindable;

public:
    Graphics(HWND hwnd, int width, int height);
    Graphics(const Graphics&) = delete;
    Graphics& operator=(const Graphics&) = delete;

    ~Graphics();

    ID3D11DeviceContext* GetContext() const { return pContext.Get(); }

    void BeginFrame(float R, float G, float B);
    void EndFrame();


    void DrawIndexed(UINT count);
    void Text(const std::wstring& str, int fontSize, float x, float y, const Color& color = {1, 1, 1, 1},
              float width = 200, float height = 10);

    DirectX::XMMATRIX GetProjection() const;
    void SetProjection(DirectX::FXMMATRIX proj);

    void SetCamera(DirectX::FXMMATRIX cam) { camera = cam; };
    DirectX::XMMATRIX GetCamera() const { return camera; };

    void EnableAlphaBlending();
    void DisableAlphaBlending();


    // 渲染到纹理功能
    void CreateRenderTargetTexture(int width, int height);
    void SetRenderTargetToTexture();
    void SetRenderTargetToBackBuffer();
    ID3D11ShaderResourceView* GetSceneTextureSRV() const;
    void ResizeRenderTargetTexture(int width, int height);

    bool IsOptimalSize(int width, int height) const
    {
        return width == sceneTextureWidth && height == sceneTextureHeight;
    }

    void CreateSceneD2DRenderTarget();
    void SetD2DTargetToScene();
    void SetD2DTargetToBackBuffer();

private:
    void InitD3D(HWND hwnd);
    void InitD2D();

    int Width;
    int Height;
    bool imguiEnabled = true;
    DirectX::XMMATRIX camera;
    DirectX::XMMATRIX projection;


    void CreateBlendState();
    ComPtr<ID3D11BlendState> pBlendState;
    ComPtr<ID3D11Device> pDevice;
    ComPtr<IDXGISwapChain> pSwap;
    ComPtr<ID3D11DeviceContext> pContext;
    ComPtr<ID3D11RenderTargetView> pTarget;
    ComPtr<ID3D11DepthStencilView> pDSV;

    // 渲染到纹理相关
    ComPtr<ID3D11Texture2D> pSceneTexture;
    ComPtr<ID3D11RenderTargetView> pSceneRTV;
    ComPtr<ID3D11ShaderResourceView> pSceneSRV;
    ComPtr<ID3D11Texture2D> pSceneDepthStencil;
    ComPtr<ID3D11DepthStencilView> pSceneDSV;
    int sceneTextureWidth = 1280;
    int sceneTextureHeight = 720;

    //D2D
    ComPtr<ID2D1Factory> pD2DFactory;
    ComPtr<ID2D1RenderTarget> pD2DRenderTarget;
    ComPtr<IDWriteFactory> pDwriteFactory;
    ComPtr<ID2D1SolidColorBrush> pD2DBrush;

    ComPtr<ID2D1DeviceContext> pD2DDeviceContext;

    std::unordered_map<int, ComPtr<IDWriteTextFormat>> textFormatCache;
    ComPtr<IDWriteTextFormat> GetTextFormat(float fontSize, const std::wstring& fontFamily = L"宋体");
    void CreateDefaultTextFormats();
    // D2D - Render to Texture
    ComPtr<ID2D1RenderTarget> currentD2DTarget;
    ComPtr<ID2D1RenderTarget> pD2DSceneRenderTarget;
};
