#include "ntxpch.h"
#include "DetailCustomManager.h"
#include "imgui.h"
#include "DetailCustomizations/DetailCustomizationBase.h"

void DetailCustomManager::Init()
{
	m_DetailCustomList.push_back(std::make_unique<StaticMeshCompDetailCustom>());
	m_DetailCustomList.push_back(std::make_unique<SceneCompDetailCustom>());
	m_DetailCustomList.push_back(std::make_unique<PointLightCompDetailCustom>());
	m_DetailCustomList.push_back(std::make_unique<BillboardCompDetailCustom>());


	RegisterList();
}

void DetailCustomManager::RegisterList()
{
	for (auto& Reg : m_DetailCustomList)
	{
		Register(Reg->_GetClassName(), [this, regPtr = Reg.get()](ComponentBase* component)
		{
			regPtr->Register(component);
		});
	}
}


DetailCustomManager::DetailCustomManager()
{
	
}

void DetailCustomManager::Register(std::string ClassName, FuncType Func)
{
	m_DetailCustomMap[ClassName] = Func;
}

void DetailCustomManager::UnRegister(std::string ClassName)
{
	m_DetailCustomMap.erase(ClassName);
}

void DetailCustomManager::Register(std::unique_ptr<IDetailCustomization> Class)
{
	m_DetailCustomList.push_back(std::move(Class));
}

DetailCustomManager::FuncType DetailCustomManager::FindRegisterByClassName(std::string ClassName)
{
	auto it = m_DetailCustomMap.find(ClassName);
	if (it != m_DetailCustomMap.end())
	{
		return it->second;
	}
	return FuncType();
}

