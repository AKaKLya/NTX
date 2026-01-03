#include "ntxpch.h"
#include "Graphics.h"
#include <comdef.h>
#include <d3dcompiler.h>
#include <filesystem>
#include "backends/imgui_impl_dx11.h"
#include "backends/imgui_impl_win32.h"


/**
* @brief 构造函数，初始化Direct3D 11设备,交换链和深度模板缓冲区
* @param hwnd 窗口句柄
*/
Graphics::Graphics(HWND hwnd, int width, int height)
{
    Width = width;
    Height = height;
    InitD3D(hwnd);
    InitD2D();
    CreateBlendState();
    EnableAlphaBlending();
    ImGui_ImplDX11_Init(pDevice.Get(), pContext.Get());

    //RT
    CreateRenderTargetTexture(Width, Height);
    CreateSceneD2DRenderTarget();
    SetD2DTargetToBackBuffer();
    CreateDefaultTextFormats();
    //EnableAlphaBlending();
}

Graphics::~Graphics()
{
   
}

void Graphics::BeginFrame(float R, float G, float B)
{
    if (imguiEnabled)
    {
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
    }

    const float color[] = {R, G, B, 1.0f};
    pContext->ClearRenderTargetView(pTarget.Get(), color);
    pContext->ClearDepthStencilView(pDSV.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0u);
}

void Graphics::SetRenderTargetToTexture()
{
    pContext->OMSetRenderTargets(1, pSceneRTV.GetAddressOf(), pSceneDSV.Get());

    // 清除渲染目标
    constexpr float clearColor[] = {0.1f, 0.1f, 0.1f, 1.0f};
    pContext->ClearRenderTargetView(pSceneRTV.Get(), clearColor);
    pContext->ClearDepthStencilView(pSceneDSV.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);

    // 设置视口
    D3D11_VIEWPORT vp;
    vp.Width = static_cast<float>(sceneTextureWidth);
    vp.Height = static_cast<float>(sceneTextureHeight);
    vp.MinDepth = 0.0f;
    vp.MaxDepth = 1.0f;
    vp.TopLeftX = 0.0f;
    vp.TopLeftY = 0.0f;
    pContext->RSSetViewports(1u, &vp);
}

void Graphics::SetRenderTargetToBackBuffer()
{
    pContext->OMSetRenderTargets(1, pTarget.GetAddressOf(), pDSV.Get());
}

void Graphics::EndFrame()
{
    if (imguiEnabled)
    {
        // 确保在渲染 ImGui 前设备上下文处于正确状态
        pContext->OMSetRenderTargets(1, pTarget.GetAddressOf(), pDSV.Get());

        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    }

    pSwap->Present(1, 0);
}


void Graphics::DrawIndexed(UINT count)
{
    pContext->DrawIndexed(count, 0u, 0u);
}

void Graphics::Text(const std::wstring& str, int fontSize, float x, float y, const Color& color, float width,
                    float height)
{
    auto textFormat = GetTextFormat((float)fontSize);
    if (!textFormat)
    {
        // 如果获取失败，使用默认大小
        textFormat = GetTextFormat(20.0f);
    }

    pD2DBrush->SetColor({color.R, color.G, color.B, color.A});
    D2D1_RECT_F textRect = D2D1::RectF(x, y, x + width, y + height);
    currentD2DTarget->DrawTextW(str.c_str(), static_cast<UINT32>(str.size()), textFormat.Get(), textRect,
                                pD2DBrush.Get());
    pD2DBrush->SetColor({1, 1, 1, 1});
}


DirectX::XMMATRIX Graphics::GetProjection() const
{
    return projection;
}

void Graphics::SetProjection(DirectX::FXMMATRIX proj)
{
    projection = proj;
}

void Graphics::EnableAlphaBlending()
{
    constexpr float blendFactor[] = {0.0f, 0.0f, 0.0f, 0.0f};
    pContext->OMSetBlendState(pBlendState.Get(), blendFactor, 0xFFFFFFFF);
}

void Graphics::DisableAlphaBlending()
{
    pContext->OMSetBlendState(nullptr, nullptr, 0xFFFFFFFF);
}

void Graphics::CreateBlendState()
{
    D3D11_BLEND_DESC blendDesc = {};
    blendDesc.RenderTarget[0].BlendEnable = TRUE;
    blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
    blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ZERO;
    blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

    pDevice->CreateBlendState(&blendDesc, &pBlendState);
}

ComPtr<IDWriteTextFormat> Graphics::GetTextFormat(float fontSize, const std::wstring& fontFamily)
{
    int key = static_cast<int>(fontSize * 10);

    // 查找缓存
    auto it = textFormatCache.find(key);
    if (it != textFormatCache.end())
    {
        return it->second;
    }

    // 创建新的文本格式
    ComPtr<IDWriteTextFormat> textFormat;
    pDwriteFactory->CreateTextFormat(fontFamily.c_str(), nullptr,
                                     DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                     fontSize, L"zh-cn", &textFormat);

    {
        // 设置文本对齐方式
        textFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        textFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);

        // 添加到缓存
        textFormatCache[key] = textFormat;
    }

    return textFormat;
}

void Graphics::CreateDefaultTextFormats()
{
    std::vector<float> defaultSizes = {25.0f, 28.0f, 32.0f};
    for (float size : defaultSizes)
    {
        GetTextFormat(size);
    }
}


void Graphics::CreateRenderTargetTexture(int width, int height)
{
    sceneTextureWidth = width;
    sceneTextureHeight = height;

    // 创建场景纹理
    D3D11_TEXTURE2D_DESC textureDesc = {};
    textureDesc.Width = width;
    textureDesc.Height = height;
    textureDesc.MipLevels = 1;
    textureDesc.ArraySize = 1;
    textureDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    textureDesc.SampleDesc.Count = 1;
    textureDesc.SampleDesc.Quality = 0;
    textureDesc.Usage = D3D11_USAGE_DEFAULT;
    textureDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    textureDesc.CPUAccessFlags = 0;
    textureDesc.MiscFlags = 0;

    pDevice->CreateTexture2D(&textureDesc, nullptr, &pSceneTexture);

    // 创建渲染目标视图
    D3D11_RENDER_TARGET_VIEW_DESC rtvDesc = {};
    rtvDesc.Format = textureDesc.Format;
    rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
    rtvDesc.Texture2D.MipSlice = 0;

    pDevice->CreateRenderTargetView(pSceneTexture.Get(), &rtvDesc, &pSceneRTV);

    // 创建着色器资源视图
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = textureDesc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MostDetailedMip = 0;
    srvDesc.Texture2D.MipLevels = 1;

    pDevice->CreateShaderResourceView(pSceneTexture.Get(), &srvDesc, &pSceneSRV);

    // 创建深度模板缓冲区
    D3D11_TEXTURE2D_DESC depthDesc = {};
    depthDesc.Width = width;
    depthDesc.Height = height;
    depthDesc.MipLevels = 1;
    depthDesc.ArraySize = 1;
    depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthDesc.SampleDesc.Count = 1;
    depthDesc.SampleDesc.Quality = 0;
    depthDesc.Usage = D3D11_USAGE_DEFAULT;
    depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    depthDesc.CPUAccessFlags = 0;
    depthDesc.MiscFlags = 0;

    pDevice->CreateTexture2D(&depthDesc, nullptr, &pSceneDepthStencil);

    // 创建深度模板视图
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
    dsvDesc.Format = depthDesc.Format;
    dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    dsvDesc.Texture2D.MipSlice = 0;

    pDevice->CreateDepthStencilView(pSceneDepthStencil.Get(), &dsvDesc, &pSceneDSV);
}

ID3D11ShaderResourceView* Graphics::GetSceneTextureSRV() const
{
    return pSceneSRV.Get();
}

void Graphics::ResizeRenderTargetTexture(int width, int height)
{
    // 如果尺寸没有变化，直接返回
    if (width == sceneTextureWidth && height == sceneTextureHeight)
    {
        return;
    }

    // 确保在释放资源前解绑
    ID3D11ShaderResourceView* nullSRV[] = {nullptr};
    pContext->PSSetShaderResources(0, 1, nullSRV);

    // 释放现有资源
    pSceneTexture.Reset();
    pSceneRTV.Reset();
    pSceneSRV.Reset();
    pSceneDepthStencil.Reset();
    pSceneDSV.Reset();

    // 更新尺寸
    sceneTextureWidth = width;
    sceneTextureHeight = height;

    // 重新创建纹理
    CreateRenderTargetTexture(width, height);
}

void Graphics::CreateSceneD2DRenderTarget()
{
    // 为场景纹理创建D2D渲染目标
    ComPtr<IDXGISurface> sceneSurface;
    pSceneTexture.As(&sceneSurface);

    D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_PREMULTIPLIED));

    pD2DFactory->CreateDxgiSurfaceRenderTarget(sceneSurface.Get(), &props,
                                               &pD2DSceneRenderTarget);
}

void Graphics::SetD2DTargetToScene()
{
    // 如果当前目标是后台缓冲区，先结束绘制
    if (currentD2DTarget == pD2DRenderTarget)
    {
        currentD2DTarget->EndDraw();
    }

    // 切换到场景纹理的D2D渲染目标
    currentD2DTarget = pD2DSceneRenderTarget;


    // 开始新的绘制会话
    currentD2DTarget->BeginDraw();
}

void Graphics::SetD2DTargetToBackBuffer()
{
    // 如果当前目标是场景目标，先结束绘制
    if (currentD2DTarget == pD2DSceneRenderTarget)
    {
        currentD2DTarget->EndDraw();
    }

    // 切换回后台缓冲区的D2D渲染目标
    currentD2DTarget = pD2DRenderTarget;

    // 开始新的绘制会话
    currentD2DTarget->BeginDraw();
}

void Graphics::InitD3D(HWND hwnd)
{
    // 初始化交换链描述结构体
    DXGI_SWAP_CHAIN_DESC scd = {};

    // 配置交换链缓冲区参数
    scd.BufferDesc.Width = Width; // 自动适配窗口宽度
    scd.BufferDesc.Height = Height; // 自动适配窗口高度
    scd.BufferDesc.RefreshRate.Denominator = 0;
    scd.BufferDesc.RefreshRate.Numerator = 0;
    scd.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM; // For D2D
    scd.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
    scd.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;

    // 配置多重采样
    scd.SampleDesc.Count = 4;
    scd.SampleDesc.Quality = 0;
    scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; // 作为渲染目标使用
    scd.BufferCount = 1; // 双缓冲
    scd.OutputWindow = hwnd; // 绑定输出窗口
    scd.Windowed = TRUE; // 窗口模式
    scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD; // 交换后丢弃缓冲区内容
    scd.Flags = 0;

    // 创建设备和交换链
    UINT createDeviceFlags = D3D11_CREATE_DEVICE_BGRA_SUPPORT; // Direct2D需要支持BGRA格式
    createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
    HRESULT hr = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags, nullptr,
                                               0, D3D11_SDK_VERSION,
                                               &scd, &pSwap, &pDevice, nullptr, &pContext);


    // 获取后台缓冲区并创建渲染目标视图
    ComPtr<ID3D11Texture2D> pBackBuffer;
    pSwap->GetBuffer(0, __uuidof(ID3D11Texture2D), &pBackBuffer);

    D3D11_RENDER_TARGET_VIEW_DESC rtvDesc = {};
    rtvDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DMS;
    pDevice->CreateRenderTargetView(pBackBuffer.Get(), &rtvDesc, &pTarget);


    //------------------//
    // 创建深度模板状态
    D3D11_DEPTH_STENCIL_DESC dsDesc = {};
    dsDesc.DepthEnable = TRUE; // 启用深度测试
    dsDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL; // 允许写入深度缓冲区
    dsDesc.DepthFunc = D3D11_COMPARISON_LESS; // 深度比较函数：小于
    ComPtr<ID3D11DepthStencilState> pDSState;
    pDevice->CreateDepthStencilState(&dsDesc, &pDSState);

    // 绑定深度模板状态
    pContext->OMSetDepthStencilState(pDSState.Get(), 1u);

    // 创建深度模板纹理
    ComPtr<ID3D11Texture2D> pDepthStencil;
    D3D11_TEXTURE2D_DESC descDepth = {};
    descDepth.Width = Width; // 纹理宽度
    descDepth.Height = Height; // 纹理高度
    descDepth.MipLevels = 1u; // Mipmap层级
    descDepth.ArraySize = 1u; // 数组大小
    descDepth.Format = DXGI_FORMAT_D24_UNORM_S8_UINT; // Depth Stencil
    descDepth.SampleDesc.Count = 4; // 采样数
    descDepth.SampleDesc.Quality = 0; // 采样质量
    descDepth.Usage = D3D11_USAGE_DEFAULT; // 默认用途
    descDepth.BindFlags = D3D11_BIND_DEPTH_STENCIL; // 绑定为深度模板缓冲区
    pDevice->CreateTexture2D(&descDepth, nullptr, &pDepthStencil);

    // 创建深度模板视图
    D3D11_DEPTH_STENCIL_VIEW_DESC descDSV = {};
    descDSV.Format = DXGI_FORMAT_D24_UNORM_S8_UINT; // 32位深度格式
    descDSV.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMS; // 2D纹理视图
    descDSV.Texture2D.MipSlice = 0u; // Mipmap切片
    pDevice->CreateDepthStencilView(pDepthStencil.Get(), &descDSV, &pDSV);

    // 绑定渲染目标和深度模板视图到输出合并阶段
    pContext->OMSetRenderTargets(1u, pTarget.GetAddressOf(), pDSV.Get());

    // 配置视口
    D3D11_VIEWPORT vp;
    vp.Width = static_cast<float>(Width); // 视口宽度
    vp.Height = static_cast<float>(Height); // 视口高度
    vp.MinDepth = 0.0f; // 最小深度值
    vp.MaxDepth = 1.0f; // 最大深度值
    vp.TopLeftX = 0.0f; // 左上角X坐标
    vp.TopLeftY = 0.0f; // 左上角Y坐标
    pContext->RSSetViewports(1u, &vp); // 设置视口
}

void Graphics::InitD2D()
{
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, pD2DFactory.GetAddressOf());

    ComPtr<IDXGISurface> surface;
    pSwap->GetBuffer(0, IID_PPV_ARGS(surface.GetAddressOf()));

    D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties
        (D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_PREMULTIPLIED));

    pD2DFactory->CreateDxgiSurfaceRenderTarget(surface.Get(), &props, pD2DRenderTarget.GetAddressOf());

    DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                        reinterpret_cast<IUnknown**>(pDwriteFactory.GetAddressOf()));


    pD2DRenderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::White), pD2DBrush.GetAddressOf());
}



