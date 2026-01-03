#include "ntxpch.h"
#include "DetailCustomLibrary.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "Core/HAL/FileSystem.h"

namespace DetailCustomLibrary
{
	void DrawVec3Control(const std::string& Label, DirectX::XMFLOAT3& Values, const char* Format,float ResetValue, float ColumnWidth)
	{
        ImGui::PushID(Label.c_str());
        ImGui::Columns(2);

        ImGui::SetColumnWidth(0, ColumnWidth);
        ImGui::Text(Label.c_str());
        ImGui::NextColumn();

        ImGui::PushMultiItemsWidths(3, ImGui::CalcItemWidth());
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2{ 0,0 });

        float lineHeight = GImGui->Font->FontSize + GImGui->Style.FramePadding.y * 2.0f;
        ImVec2 buttonSize = { lineHeight + 3.0f, lineHeight };


        //----------- X -------------//
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4{ 0.8f,0.1f,0.15f,1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4{ 0.9f,0.2f,0.2f,1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4{ 0.8f,0.1f,0.15f,1.0f });

        if (ImGui::Button("X", buttonSize))
        {
            Values.x = ResetValue;
        }
        ImGui::PopStyleColor(3);
        ImGui::SameLine();
        ImGui::DragFloat("##X", &Values.x, 0.1f, 0.0f, 0.0f, Format);
        ImGui::PopItemWidth();
        ImGui::SameLine();

        //----------- Y -------------//
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4{ 0.2f,0.7f,0.2f,1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4{ 0.3f,0.8f,0.3f,1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4{ 0.2f,0.7f,0.2f,1.0f });

        if (ImGui::Button("Y", buttonSize))
        {
            Values.y = ResetValue;
        }
        ImGui::PopStyleColor(3);
        ImGui::SameLine();
        ImGui::DragFloat("##Y", &Values.y, 0.1f, 0.0f, 0.0f, Format);
        ImGui::PopItemWidth();
        ImGui::SameLine();

        //----------- Z -------------//
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4{ 0.1f,0.25f,0.8f,1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4{ 0.2f,0.35f,0.9f,1.0f });
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4{ 0.1f,0.25f,0.8f,1.0f });

        if (ImGui::Button("Z", buttonSize))
        {
            Values.z = ResetValue;
        }
        ImGui::PopStyleColor(3);
        ImGui::SameLine();
        ImGui::DragFloat("##Z", &Values.z, 0.1f, 0.0f, 0.0f, Format);
        ImGui::PopItemWidth();

        ImGui::PopStyleVar();

        ImGui::Columns(1);

        ImGui::PopID();
	}

    void DrawFileSelector(const std::string& Folder, const std::string& Label, std::function<void(const std::string&)> Func)
    {
        static int current_item = 0;
        static std::vector<std::string> file_items;
        static std::vector<std::string> file_paths;

        file_items.clear();
        file_paths.clear();

        std::filesystem::path AssetPath = FileSystem::Get().GetAssetPath() / Folder;

        for (const auto& entry : std::filesystem::directory_iterator(AssetPath))
        {
            if (entry.is_regular_file())
            {
                std::string filename = entry.path().filename().string();
                std::string fullPath = entry.path().string();

                file_items.push_back(filename);
                file_paths.push_back(fullPath);
            }
        }

        if (ImGui::BeginCombo("##TextureCombo", FileSystem::Get().GetFileNameByPath(Label).c_str()))
        {
            static bool needsRefresh = true;
            if (needsRefresh)
            {
                needsRefresh = false;
            }

            for (int i = 0; i < file_items.size(); i++)
            {
                bool is_selected = (current_item == i);
                if (ImGui::Selectable(file_items[i].c_str(), is_selected))
                {
                    current_item = i;
                    Func(file_paths[i]);
                }
            }

            ImGui::EndCombo();
        }
        else
        {
            static bool needsRefresh = true;
            needsRefresh = true;
        }
    }

    void OnDragTarget(const std::string& DragType, std::function<void(const std::string&)> Func)
    {
        if (ImGui::BeginDragDropTarget())
        {
            if (const ImGuiPayload* ImGuiPayload = ImGui::AcceptDragDropPayload(DragType.c_str()))
            {
                const wchar_t* path = (const wchar_t*)ImGuiPayload->Data;
                std::string Path = FileSystem::Get().CombineAssetPath(path);
                Func(Path);
            }
            ImGui::EndDragDropTarget();
        }
    }
}