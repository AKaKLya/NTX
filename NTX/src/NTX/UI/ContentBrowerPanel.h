#pragma once
#include <filesystem>
#include <unordered_map>
#include <memory>
#include "Graphics/Bindable/Texture.h"

class Texture;

class ContentBrowerPanel
{
public:
	ContentBrowerPanel();
	~ContentBrowerPanel() = default;

	void OnImGuiRender();

private:
	std::filesystem::path m_CurrentDirectory;
	std::filesystem::path m_AssetPath;
    // ICON
    std::unique_ptr<Texture> m_DirectoryIcon;
    std::unique_ptr<Texture> m_FileIcon;

    void LoadIcons();
};

