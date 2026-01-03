#include "ntxpch.h"
#include "SceneHierarchyPanel.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "Core/GameFramework/Actor.h"
#include "Core/GameFramework/GameScene.h"
#include "DetailCustomManager.h"
#include "DetailCustomizations/DetailCustomLibrary.h"
#include "Core/GameFramework/Component/SceneComponent.h"
#include "Core/GameFramework/Component/BillboardComponent.h"
#include "Core/GameFramework/Component/PointLightComponent.h"
#include "Core/GameFramework/Component/StaticMeshComponent.h"


SceneHierarchyPanel::SceneHierarchyPanel(GameScene* scene)
{
    SetContext(scene);
}

void SceneHierarchyPanel::SetContext(GameScene* scene)
{
    m_Context = scene;
    m_SelectionContext = nullptr; // 重置选择
}

void SceneHierarchyPanel::OnImGuiRender()
{
    ImGui::Begin("Scene Hierarchy");



    if (m_Context)
    {
		if (ImGui::Button("Create Actor"))
		{
			AActor* SpanwdActor = m_Context->SpawnActor<AActor>();
            m_SelectionContext = SpanwdActor;
		}

        for (const auto& actor : m_Context->m_Actors)
        {
            DrawEntityNode(actor.get());
        }
    }

    // 点击空白处取消选择
    if (ImGui::IsMouseDown(0) && ImGui::IsWindowHovered())
    {
        m_SelectionContext = nullptr;
    }

   
    ImGui::End();


    ImGui::Begin("Properties");
    if (m_SelectionContext)
    {
        DrawComponents(m_SelectionContext);
    }

    ImGui::End();
}

void SceneHierarchyPanel::SetSelectionContext(AActor* actor)
{
    m_SelectionContext = actor;
}

void SceneHierarchyPanel::DrawEntityNode(AActor* actor)
{
    if (!actor) return;

    // 使用TreeNode显示Actor
    ImGuiTreeNodeFlags flags = ((m_SelectionContext == actor) ? ImGuiTreeNodeFlags_Selected : 0)
        | ImGuiTreeNodeFlags_OpenOnArrow
        | ImGuiTreeNodeFlags_SpanAvailWidth;

    bool isOpen = ImGui::TreeNodeEx(actor, flags, actor->Name.c_str());

    // 点击选择
    if (ImGui::IsItemClicked())
    {
        m_SelectionContext = actor;
    }

    if (isOpen)
    {
        // 这里可以添加子对象的显示（如果有的话）
        ImGui::TreePop();
    }
}

void SceneHierarchyPanel::DrawComponents(AActor* actor)
{
    if (!actor) return;
    // 显示Actor的基本信息
    ImGui::Text("Class: %s", actor->ClassName.c_str());

    char buffer[256];
    strcpy(buffer, actor->Name.c_str());
    if (ImGui::InputText("##Name", buffer, 256))
    {
        actor->Name = buffer; 
    }

    ImGui::Separator();
    const ImGuiTreeNodeFlags treeNodeFlags = ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_Framed 
        | ImGuiTreeNodeFlags_SpanAvailWidth | ImGuiTreeNodeFlags_AllowItemOverlap | ImGuiTreeNodeFlags_FramePadding;

	ImGui::SameLine();
    ImGui::Spacing();
    ImGui::PushItemWidth(-1);
	if (ImGui::Button("Add Component"))
	{
		ImGui::OpenPopup("AddComponent");
	}

	if (ImGui::BeginPopup("AddComponent"))
	{
		if (ImGui::MenuItem("StaticMeshComponent"))
		{
			m_SelectionContext->AddComponent<StaticMeshComponent>();
			ImGui::CloseCurrentPopup();
		}

		if (ImGui::MenuItem("BillboardComponent"))
		{
			m_SelectionContext->AddComponent<BillboardComponent>();
			ImGui::CloseCurrentPopup();
		}

		if (ImGui::MenuItem("PointLightComponent"))
		{
			m_SelectionContext->AddComponent<PointLightComponent>();
			ImGui::CloseCurrentPopup();
		}

		ImGui::EndPopup();
	}
    ImGui::PopItemWidth();

    // 显示组件
    ComponentBase* RootComp = actor->GetRootComponent();
    if (RootComp)
    {
        auto Func = DetailCustomManager::Get().FindRegisterByClassName(RootComp->_GetClassName());
        if (ImGui::TreeNodeEx(RootComp->_GetClassName().c_str(), treeNodeFlags))
        {
            if (Func)
            {
                Func(RootComp);
                ImGui::Spacing();
            }
            ImGui::TreePop();
        }
    }
   

    ComponentBase* CompToRemove = nullptr;

    auto components = actor->GetAllComponents();
    if (!components.empty())
    {
        for (auto* component : components)
        {
            if (component)
            {
                auto Func = DetailCustomManager::Get().FindRegisterByClassName(component->_GetClassName());

                ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(4,4));
                if (ImGui::TreeNodeEx(component->_GetClassName().c_str(), treeNodeFlags))
                {
					ImGui::SameLine(ImGui::GetWindowWidth() - 25.f);
					if (ImGui::Button("+",ImVec2(20,20)))
					{
						ImGui::OpenPopup("ComponentSettings");
					}
                  
                    bool bShoudeRemove = false;
					if (ImGui::BeginPopup("ComponentSettings"))
					{
                        if(ImGui::MenuItem("Remove Component"))
						{
							bShoudeRemove = true;
                            CompToRemove = component;
						}
						ImGui::EndPopup();
					}

                    if (Func)
                    {
                        Func(component);
                        ImGui::Spacing();
                    }
                    ImGui::TreePop();
                }
                ImGui::PopStyleVar();
            }
        }
        if(CompToRemove)
		{
			actor->RemoveComponent(CompToRemove);
		}
    }
    
}