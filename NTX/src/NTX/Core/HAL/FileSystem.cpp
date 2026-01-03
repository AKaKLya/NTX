#include "ntxpch.h"
#include "FileSystem.h"
#include "Core/Utilities/FunctionLibrary/FunctionLibrary.h"

FileSystem::FileSystem()
{
	AssetPath = "assets";
}

FileSystem::~FileSystem()
{

}

std::string FileSystem::CombineAssetPath(const std::string& assetPath)
{
	auto wstr = std::wstring(assetPath.begin(),assetPath.end());
	auto _Path = std::filesystem::path(AssetPath / wstr.c_str());
	std::string Path = FunctionLibrary::wstring_to_utf8(_Path);

	return Path;
}

std::string FileSystem::CombineAssetPath(const wchar_t* assetPath)
{
	auto _Path = std::filesystem::path(AssetPath / assetPath);
	std::string Path = FunctionLibrary::wstring_to_utf8(_Path);

	return Path;
}

std::string FileSystem::GetFileNameByPath(const std::string& path)
{
	return std::filesystem::path(path).filename().string();
}