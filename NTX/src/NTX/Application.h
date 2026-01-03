#pragma once
#include "Windows/Window.h"
#include <memory>
#include "UI/ImguiManager.h"
#include "Core/GameFramework/AudioManager.h"

#include "UI/SceneHierarchyPanel.h"
#include "Graphics/Drawable/Model.h"
#include "UI/ContentBrowerPanel.h"
class Application
{
public:
    Application();
    virtual ~Application();
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void Run();
    void DoFrame();

protected:
    void ShutDown();
    bool bRunning = true;
    float Width;
    float Height;
    float AspectRatio;

    float speed_factor = 1.0f;
    float DeletaTime = 0.016f;
    class RuntimeGlobalContext* GlobalContext;
   
    size_t nDrawables = 180;
    std::unique_ptr<ImguiManager> m_ImGuiManager;
    std::unique_ptr<class GameScene> m_Scene;
    std::unique_ptr<Window> m_Window;
};

Application* CreateApplication();
