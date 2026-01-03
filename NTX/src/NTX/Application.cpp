#include "ntxpch.h"
#include "Application.h"
#include "Graphics/Drawable/Text.h"
#include "Core/GameFramework/RuntimeGlobalContext.h"
#include "Core/GameFramework/TickManager.h"

#include "Core/GameFramework/GameScene.h"
#include "Graphics/Camera.h"


namespace dx = DirectX;

Application::Application()
{
	GlobalContext = &RuntimeGlobalContext::GetInstance();
    GlobalContext->StartSystems();
    Width = 1920;
    Height = 1040;
    m_ImGuiManager = std::make_unique<ImguiManager>(Width, Height);


    AspectRatio = Height / Width;
    m_Window = std::make_unique<Window>(static_cast<int>(Width), static_cast<int>(Height), L"NTX");

    m_Window->OnWindowClose = [this]()
    {
        ShutDown();
    };
    m_Window->Gfx()->SetProjection(dx::XMMatrixPerspectiveLH(1.0f, Height / Width, 0.5f, 500.0f));

    GlobalContext->m_Gfx = m_Window->Gfx();
    GlobalContext->m_Window = m_Window.get();

    m_Scene = std::make_unique<GameScene>();
    GlobalContext->m_CurrentScene = m_Scene.get();
   
    m_ImGuiManager->SetGameScene(m_Scene.get());
    m_ImGuiManager->bReadyRender = true;

  
    //texts.push_back(std::make_unique<Text>(L"Hello World", 40, (float)600, 100.f, 600.f,100.f, Color(.98f,0.59f,0.06f,1.f), Color(0.f,0.f,0.f,1.f),2.f,2.f));
}

Application::~Application()
{

}

void Application::Run()
{
    TickManager* TickManager = RuntimeGlobalContext::GetInstance().m_TickManager.get();
    MSG msg;
    while (true)
    {
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                RuntimeGlobalContext::GetInstance().ShutdownSystems();
                return;
            }

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        if(bRunning)
		{
			GlobalContext->DeltaTime = DeletaTime;
			GlobalContext->Time += DeletaTime;
			GlobalContext->m_Keyboard->ProcessHeldKeys();
			TickManager->Tick(DeletaTime);
			DoFrame();
		}
    }
}

void Application::DoFrame()
{
    Graphics* gfx = m_Window->Gfx();
    gfx->BeginFrame(0.07f, 0.07f, 0.07f);

    // 渲染场景
    gfx->DisableAlphaBlending();
    gfx->SetRenderTargetToTexture();
    gfx->SetD2DTargetToScene();
    
    if (m_Scene->cam)
    {
        gfx->SetCamera(m_Scene->cam->GetMatrix());
    }
    m_Scene->BeginLight();
    m_Scene->OnRender(DeletaTime);
    m_Scene->EndLight();

    // 切换回后台缓冲区
 //   gfx.SetRenderTargetToBackBuffer();
 //   gfx.SetD2DTargetToBackBuffer();
 //   gfx.EnableAlphaBlending();

    m_ImGuiManager->OnImGuiRender();
    
    gfx->EndFrame();
}

void Application::ShutDown()
{
    bRunning = false;
    m_Scene->DestroyScene();
}


/*
if(GlobalContext->Time <7)
{
    int Second = 5 - (int)(GlobalContext->Time);
    std::wstring Textstr = L"生化幽灵出现前 " + std::to_wstring(Second) + L" 秒";
    if (Second <= 0)
    {
        Textstr = L"生化幽灵已出现";
    }
    for (const auto& t : texts)
    {
        t->SetText(Textstr);
        t->Draw();
    }
}*/