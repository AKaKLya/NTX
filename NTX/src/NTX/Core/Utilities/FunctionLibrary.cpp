#include "ntxpch.h"
#include "FunctionLibrary.h"

std::string FunctionLibrary::wstring_to_utf8(const std::wstring& wstr)
{
	if (wstr.empty()) return std::string();

	int size_needed = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), nullptr, 0, nullptr, nullptr);

	std::string str(size_needed, 0);
	WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), (int)wstr.size(), &str[0], size_needed, nullptr, nullptr);
	return str;
}


std::string FunctionLibrary::RightString(const std::string& str, const std::string& right)
{
	auto LastPos = str.find_last_of(right);
	std::string RightStr = str.substr(LastPos + 1);
	return RightStr;
}
