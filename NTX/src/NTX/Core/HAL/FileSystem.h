#pragma once
#include <string>
#include <filesystem>

class FileSystem
{
public:
	FileSystem();
	~FileSystem();

	static FileSystem& Get()
	{
		static FileSystem instance;
		return instance;
	}

	std::string CombineAssetPath(const std::string& assetPath);
	std::string CombineAssetPath(const wchar_t* assetPath);
	std::string GetFileNameByPath(const std::string& path);
	std::filesystem::path GetAssetPath() const { return AssetPath; }
private:
	std::filesystem::path AssetPath;
};

