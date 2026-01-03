#include "ntxpch.h"
#include "BillboardCompDetailCustom.h"
#include "Core/Utilities/FunctionLibrary/FunctionLibrary.h"
#include "imgui.h"
#include "UI/DetailCustomizations/DetailCustomLibrary.h"
#include "Core/GameFramework/Component/BillboardComponent.h"

void BillboardCompDetailCustom::Register(ComponentBase* component)
{
	BillboardComponent* BillboardComp = static_cast<BillboardComponent*>(component);
	if (BillboardComp)
	{
		std::string TexPath = BillboardComp->GetTexPath();

		ImGui::Text("Texture:");

		auto SetTexPath = [BillboardComp](const std::string& Path)
			{
				BillboardComp->SetTexPath(Path);
			};

		DetailCustomLibrary::OnDragTarget("CONTENT_BROWSER_ITEM", SetTexPath);
		DetailCustomLibrary::DrawFileSelector("Resources", TexPath, SetTexPath);
	}
}

std::string BillboardCompDetailCustom::_GetClassName()
{
	return BillboardComponent::GetStaticClassName();
}
