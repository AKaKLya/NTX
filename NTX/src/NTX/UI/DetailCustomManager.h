#pragma once
#include <string>
#include <unordered_map>
#include <functional>
#include <vector>
#include "DetailCustomizations/DetailCustomization.h"
#include <memory>

class DetailCustomManager
{
public:
	using FuncType = std::function<void(class ComponentBase*)>;
	static DetailCustomManager& Get()
	{
		static DetailCustomManager instance;
		return instance;
	}
	void Init();
	DetailCustomManager();
	void Register(std::string ClassName,FuncType Func);
	void UnRegister(std::string ClassName);
	void Register(std::unique_ptr<IDetailCustomization> Class);
	FuncType FindRegisterByClassName(std::string ClassName);
private:
	void RegisterList();
	std::unordered_map<std::string,FuncType> m_DetailCustomMap;
	std::vector<std::unique_ptr<IDetailCustomization>> m_DetailCustomList;
};

