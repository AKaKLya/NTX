#include "ntxpch.h"
#include "ContentBrowerPanel.h"
#include "imgui.h"
#include "Graphics/Bindable/Texture.h"
#include "Core/HAL/FileSystem.h"

ContentBrowerPanel::ContentBrowerPanel()
{
    m_CurrentDirectory = FileSystem::Get().GetAssetPath();
    m_AssetPath = m_CurrentDirectory;
}

void ContentBrowerPanel::OnImGuiRender()
{
    // 确保图标已加载
    if (!m_DirectoryIcon || !m_FileIcon)
    {
        LoadIcons();
        return;
    }

    ImGui::Begin("Content Browser",nullptr, ImGuiWindowFlags_NoMove);

    if (m_CurrentDirectory != std::filesystem::path(m_AssetPath))
    {
        if (ImGui::Button("<-"))
        {
            m_CurrentDirectory = m_CurrentDirectory.parent_path();
        }
    }

    static float padding = 16.0f;
    static float thumbnailSize = 78.f;
    float cellSize = thumbnailSize + padding;

    float panelWidth = ImGui::GetContentRegionAvail().x;
    int columnCount = static_cast<int>(panelWidth / cellSize);
    if (columnCount < 1) columnCount = 1;

    ImGui::Columns(columnCount, 0, false);

    int ID = 0;
    for (auto& directoryEntry : std::filesystem::directory_iterator(m_CurrentDirectory))
    {
        const auto& path = directoryEntry.path();
        auto relativePath = std::filesystem::relative(path, m_AssetPath);
        std::string filenameString = relativePath.filename().string();
        ImGui::PushID(filenameString.c_str());

        // 使用已加载的图标
        Texture& icon = directoryEntry.is_directory() ? *m_DirectoryIcon.get() : *m_FileIcon.get();

        // 获取DirectX11的ShaderResourceView作为纹理ID
        ImTextureID textureID = nullptr;
        
        textureID = (ImTextureID)icon.GetShaderResourceView();
        
           
        ImGui::PushStyleColor(ImGuiCol_Button,ImVec4(0,0,0,0));
        if (textureID)
        {
            // DirectX11纹理坐标：原点在左上角(0,0)，右下角(1,1)
            ImGui::ImageButton(textureID, ImVec2(thumbnailSize, thumbnailSize), ImVec2(0, 0), ImVec2(1, 1));
        }
        else
        {
            // 备用方案：如果图标未加载，显示文字按钮
            const char* buttonText = directoryEntry.is_directory() ? "[DIR]" : "[FILE]";
            ImGui::Button(buttonText, ImVec2(thumbnailSize, thumbnailSize));
        }

        if (ImGui::BeginDragDropSource())
        {
            const wchar_t* ItemPath = relativePath.c_str();
            ImGui::SetDragDropPayload("CONTENT_BROWSER_ITEM",ItemPath,(wcslen(ItemPath)+1) * sizeof(wchar_t),ImGuiCond_Once);
            ImGui::EndDragDropSource();
        }


        ImGui::PopStyleColor();
        // 处理双击事件
        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
        {
            if (directoryEntry.is_directory())
            {
                m_CurrentDirectory /= path.filename();
            }
            
        }

        // 显示文件名
        ImGui::TextWrapped(filenameString.c_str());

        ImGui::NextColumn();
        ImGui::PopID();
    }

    ImGui::Columns(1);

    // 控制滑块
 /*   ImGui::SliderFloat("Thumbnail Size", &thumbnailSize, 16, 512);
    ImGui::SliderFloat("Padding", &padding, 0, 32);*/

    ImGui::End();
}
void ContentBrowerPanel::LoadIcons()
{
	m_DirectoryIcon = std::make_unique<Texture>("assets\\Resources\\DirectoryIcon.png", 0);
	m_FileIcon = std::make_unique<Texture>("assets\\Resources\\FileIcon.png", 0);
}