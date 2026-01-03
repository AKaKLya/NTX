#pragma once

class GameScene;
class AActor;
class SceneHierarchyPanel
{
public:
    SceneHierarchyPanel() = default;
    SceneHierarchyPanel(GameScene* scene);

    void SetContext(GameScene* scene);
    void OnImGuiRender();
    void SetSelectionContext(AActor* actor);
private:
    void DrawEntityNode(AActor* actor);
    void DrawComponents(AActor* actor);

    GameScene* m_Context = nullptr;
    AActor* m_SelectionContext = nullptr;
};