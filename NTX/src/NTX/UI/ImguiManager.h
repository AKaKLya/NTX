#pragma once
#include "SceneHierarchyPanel.h"
#include "ContentBrowerPanel.h"
#include "Core/HAL/FileSystem.h"

class ImguiManager
{
public:
    ImguiManager(float width,float height);
    ~ImguiManager();

    void DockSpace();
    void OnImGuiRender();

    SceneHierarchyPanel& GetSceneHierarchyPanel() { return m_SceneHierarchyPanel; }
    void SetGameScene(class GameScene* scene);
    bool bReadyRender = false;
private:
    std::filesystem::path m_AssetPath;
    float Width = 0;
    float Height = 0;
    class Graphics* m_Graphics = nullptr;
    class GameScene* m_Scene = nullptr;
    void DrawEditorUI();
    void SetDarkThemeColors();
    bool bFirstTime = true;
    SceneHierarchyPanel m_SceneHierarchyPanel;
    ContentBrowerPanel m_ContentBrowerPanel;
};
