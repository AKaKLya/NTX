#include "ntxpch.h"
#include "ImguiManager.h"
#include "imgui.h"
#include "backends/imgui_impl_win32.cpp"
#include "backends/imgui_impl_dx11.cpp"
#include <imgui_internal.h>
#include "Core/GameFramework/GameScene.h"
#include "Core/GameFramework/Actor.h"
#include "Core/GameFramework/RuntimeGlobalContext.h"
#include "Graphics/Graphics.h"
#include "Core/Serializer/SceneSerializer.h"
#include "Graphics/Camera.h"
#include "Core/Utilities/FunctionLibrary/FunctionLibrary.h"
#include "Core/GameFramework/Physics/PhysicsSystem.h"
#include "Core/GameFramework/Component/StaticMeshComponent.h"

ImguiManager::ImguiManager(float width, float height)
    : Width(width), Height(height)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    float FrontSize = 16.0f;
    ImFont* font = io.Fonts->AddFontFromFileTTF("assets/font/JetBrainsMono-Regular.ttf", FrontSize);

    ImGui::StyleColorsDark();
    auto& style = ImGui::GetStyle();
    style.WindowMinSize.x = 350.f;
    SetDarkThemeColors();

    m_AssetPath = FileSystem::Get().GetAssetPath();
}

ImguiManager::~ImguiManager()
{
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
}

void ImguiManager::SetGameScene(GameScene* scene)
{
	m_Scene = scene;
	m_SceneHierarchyPanel.SetContext(scene);
}


void ImguiManager::OnImGuiRender()
{
    if (bReadyRender == false)
    {
        return;
    }
    if (m_Graphics == nullptr)
    {
        m_Graphics = RuntimeGlobalContext::GetInstance().m_Gfx;
        return;
    }
    DockSpace();
    m_SceneHierarchyPanel.OnImGuiRender();
    m_ContentBrowerPanel.OnImGuiRender();
    DrawEditorUI();
}

void ImguiManager::DrawEditorUI()
{
    ImGui::Begin("Left Panel");
    if (ImGui::Button("Serializer"))
    {   
        SceneSerializer serializer(m_Scene);
        serializer.Serialize("assets/Serializer/Exp.NTX");
    }

    if (ImGui::Button("DeSerializer"))
    {
        m_SceneHierarchyPanel.SetSelectionContext(nullptr);
        SceneSerializer serializer(m_Scene);
        serializer.DeSerialize("assets/Serializer/Exp.NTX");
    }
 
    ImGui::Checkbox("Simulation", &m_Scene->bPhysicsSim);

    ImGui::End();



    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("ViewPort", nullptr, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoMove);
    {
       
		if (ImGui::IsWindowHovered())
		{
            RuntimeGlobalContext::GetInstance().m_camera->bMouseInEditor = true;
		}
        else
        {
            RuntimeGlobalContext::GetInstance().m_camera->bMouseInEditor = false;
        }
        if (ImGui::IsWindowHovered() & ImGui::IsMouseClicked(ImGuiMouseButton_Left))
        {
            // 获取鼠标在ViewPort窗口中的位置
            ImVec2 mousePos = ImGui::GetMousePos();     //鼠标在整个程序窗口中的位置
            ImVec2 windowPos = ImGui::GetWindowPos();   //ViewPort左上角在程序窗口中的位置

            // 计算鼠标相对于ViewPort窗口的坐标
            float mouseX = mousePos.x - windowPos.x;
            float mouseY = mousePos.y - windowPos.y;

            // 获取窗口大小
            ImVec2 windowSize = ImGui::GetWindowSize();

            // 检查鼠标是否在显示区域内
            if (mouseX >= 0 && mouseX <= windowSize.x &&
                mouseY >= 0 && mouseY <= windowSize.y)
            {
                DirectX::XMFLOAT2 screenPos = { mouseX, mouseY };
                StaticMeshComponent* hitComponent = PhysicsSystem::Get().RaycastFromScreen(screenPos, m_Scene->cam, windowSize.x, windowSize.y);

                if (hitComponent)
                {
                    AActor* hitActor = hitComponent->GetOwner();
                    if (hitActor)
                    {
                        // 在SceneHierarchyPanel中选中该Actor
                        m_SceneHierarchyPanel.SetSelectionContext(hitActor);
                    }
                }
                else
                {
                    m_SceneHierarchyPanel.SetSelectionContext(nullptr);
                }
            }
        }
        // 获取可用内容区域
        ImVec2 contentSize = ImGui::GetContentRegionAvail();

        // 显示场景纹理 - 居中且等比例拉伸
        ID3D11ShaderResourceView* srv = m_Graphics->GetSceneTextureSRV();

        auto texId = srv;

        // 计算等比例拉伸后的尺寸
        float aspectRatio = Width / Height;
        float targetAspectRatio = contentSize.x / contentSize.y;

        ImVec2 displaySize;
        if (contentSize.x / aspectRatio <= contentSize.y)
        {
            // 宽度限制
            displaySize.x = contentSize.x;
            displaySize.y = contentSize.x / aspectRatio;
        }
        else
        {
            // 高度限制
            displaySize.y = contentSize.y;
            displaySize.x = contentSize.y * aspectRatio;
        }

        ImGui::Image(texId, displaySize, ImVec2(0, 0), ImVec2(1, 1));

        if (ImGui::BeginDragDropTarget())
        {
            if (const ImGuiPayload* ImGuiPayload = ImGui::AcceptDragDropPayload("CONTENT_BROWSER_ITEM"))
            {
                const wchar_t* path = (const wchar_t*)ImGuiPayload->Data;
                std::string Path = FileSystem::Get().CombineAssetPath(path);
                m_SceneHierarchyPanel.SetSelectionContext(nullptr);
				SceneSerializer serializer(m_Scene);
				serializer.DeSerialize(Path);
            }
            ImGui::EndDragDropTarget();
        }
    }
    ImGui::End();
    ImGui::PopStyleVar();
}

void ImguiManager::SetDarkThemeColors()
{
    auto& colors = ImGui::GetStyle().Colors;
    colors[ImGuiCol_WindowBg] = ImVec4{ 0.1f, 0.105f, 0.11f, 1.0f };
    // Headers
    colors[ImGuiCol_Header] = ImVec4{ 0.2f, 0.205f, 0.21f, 1.0f };
    colors[ImGuiCol_HeaderHovered] = ImVec4{ 0.3f, 0.305f, 0.31f, 1.0f };
    colors[ImGuiCol_HeaderActive] = ImVec4{ 0.15f, 0.1505f, 0.151f, 1.0f };

    // Buttons
    colors[ImGuiCol_Button] = ImVec4{ 0.2f, 0.205f, 0.21f, 1.0f };
    colors[ImGuiCol_ButtonHovered] = ImVec4{ 0.3f, 0.305f, 0.31f, 1.0f };
    colors[ImGuiCol_ButtonActive] = ImVec4{ 0.15f, 0.1505f, 0.151f, 1.0f };
    // Frame BG
    colors[ImGuiCol_FrameBg] = ImVec4{ 0.2f, 0.205f, 0.21f, 1.0f };
    colors[ImGuiCol_FrameBgHovered] = ImVec4{ 0.3f, 0.305f, 0.31f, 1.0f };
    colors[ImGuiCol_FrameBgActive] = ImVec4{ 0.15f, 0.1505f, 0.151f, 1.0f };
    // Tabs
    colors[ImGuiCol_Tab] = ImVec4{ 0.15f, 0.1505f, 0.151f, 1.0f };
    colors[ImGuiCol_TabHovered] = ImVec4{ 0.38f, 0.3805f, 0.381f, 1.0f };
    colors[ImGuiCol_TabActive] = ImVec4{ 0.28f, 0.2805f, 0.281f, 1.0f };
    colors[ImGuiCol_TabUnfocused] = ImVec4{ 0.15f, 0.1505f, 0.151f, 1.0f };
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4{ 0.2f, 0.205f, 0.21f, 1.0f };
    // Title
    colors[ImGuiCol_TitleBg] = ImVec4{ 0.15f, 0.1505f, 0.151f, 1.0f };
    colors[ImGuiCol_TitleBgActive] = ImVec4{ 0.15f, 0.1505f, 0.151f, 1.0f };
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4{ 0.15f, 0.1505f, 0.151f, 1.0f };
}


void ImguiManager::DockSpace()
{
	ImGuiViewport* viewport = ImGui::GetMainViewport();
	ImGui::SetNextWindowPos(viewport->WorkPos);
	ImGui::SetNextWindowSize(viewport->WorkSize);
	ImGui::SetNextWindowViewport(viewport->ID);

	ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDocking;
	window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove;
	window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
	window_flags |= ImGuiWindowFlags_NoBackground;

	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

	ImGui::Begin("DockSpace", nullptr, window_flags);
	ImGui::PopStyleVar(3);

	ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
	ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_PassthruCentralNode);

	if (bFirstTime)
	{
		bFirstTime = false;

		ImGui::DockBuilderRemoveNode(dockspace_id);
		ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_DockSpace);
		ImGui::DockBuilderSetNodeSize(dockspace_id, viewport->Size);

		// 创建更合理的布局
		ImGuiID main_id = dockspace_id;
		ImGuiID left_id = ImGui::DockBuilderSplitNode(main_id, ImGuiDir_Left, 0.14f, nullptr, &main_id);
		ImGuiID right_id = ImGui::DockBuilderSplitNode(main_id, ImGuiDir_Right, 0.26f, nullptr, &main_id);
		ImGuiID center_id = main_id;
        ImGuiID centerDown_id = ImGui::DockBuilderSplitNode(main_id, ImGuiDir_Down, 0.33f, nullptr, &main_id);
		// 将右侧区域垂直分割为上（Hierarchy）和下（Properties）两部分
		ImGuiID right_top_id = right_id;
		ImGuiID right_bottom_id = ImGui::DockBuilderSplitNode(right_top_id, ImGuiDir_Down, 0.6f, nullptr, &right_top_id);
		// right_top_id 现在占40%，right_bottom_id 占60%

		// 分配窗口到停靠节点
		ImGui::DockBuilderDockWindow("Left Panel", left_id);
		ImGui::DockBuilderDockWindow("ViewPort", center_id);
        ImGui::DockBuilderDockWindow("Content Browser", centerDown_id);
		// 将Hierarchy放在上面，Properties放在下面
		ImGui::DockBuilderDockWindow("Scene Hierarchy", right_top_id);
		ImGui::DockBuilderDockWindow("Properties", right_bottom_id);
        
		// 将控制窗口也停靠在右侧
		ImGui::DockBuilderDockWindow("Camera Control", right_id);
		ImGui::DockBuilderDockWindow("Light Control", right_id);

		// 设置节点属性以确保正确的调整行为
		ImGuiDockNode* center_node = ImGui::DockBuilderGetNode(center_id);
		if (center_node)
		{
			center_node->LocalFlags |= ImGuiDockNodeFlags_NoTabBar;
		}

		ImGui::DockBuilderFinish(dockspace_id);
	}

	ImGui::End();
}
