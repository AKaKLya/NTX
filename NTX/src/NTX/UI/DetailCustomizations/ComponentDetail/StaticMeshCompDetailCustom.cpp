#include "ntxpch.h"
#include "StaticMeshCompDetailCustom.h"
#include "imgui.h"
#include "Core/GameFramework/Component/StaticMeshComponent.h"
#include "Core/Utilities/FunctionLibrary/FunctionLibrary.h"
#include "Core/HAL/FileSystem.h"
#include "UI/DetailCustomizations/DetailCustomLibrary.h"

StaticMeshCompDetailCustom::StaticMeshCompDetailCustom()
{

}

void StaticMeshCompDetailCustom::Register(ComponentBase* component)
{
	StaticMeshComponent* StaticMeshComp = static_cast<StaticMeshComponent*>(component);
	if (StaticMeshComp)
	{
		std::string ModelPath = StaticMeshComp->GetModelPath();

		ImGui::Text("Mesh:");

		auto SetModelPath = [StaticMeshComp](const std::string& Path)
			{
				StaticMeshComp->LoadMesh(Path);
			};

		DetailCustomLibrary::OnDragTarget("CONTENT_BROWSER_ITEM", SetModelPath);
		DetailCustomLibrary::DrawFileSelector("models", ModelPath, SetModelPath);

		bool bPhysicsSim = StaticMeshComp->GetSimulation();
		if (ImGui::Checkbox("Simulation", &bPhysicsSim))
		{
			StaticMeshComp->SetSimulation(bPhysicsSim);
		}
	}
}

std::string StaticMeshCompDetailCustom::_GetClassName()
{
	return StaticMeshComponent::GetStaticClassName();
}
