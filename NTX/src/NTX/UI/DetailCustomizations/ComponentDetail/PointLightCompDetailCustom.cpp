#include "ntxpch.h"
#include "PointLightCompDetailCustom.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "Core/GameFramework/Component/PointLightComponent.h"
#include "UI/DetailCustomManager.h"

PointLightCompDetailCustom::PointLightCompDetailCustom()
{

}

void PointLightCompDetailCustom::Register(ComponentBase* component)
{
    PointLightComponent* PointLightComp = static_cast<PointLightComponent*>(component);
    if (PointLightComp)
    {
        auto Color = PointLightComp->GetLightColor();
        float Desa = PointLightComp->GetDesaturation();

        // 颜色和饱和度在同一行
        ImGui::BeginGroup();
        {
            ImGui::Text("Color");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(80);
            ImGui::ColorEdit4("##ColorEdit", &Color.x,
                ImGuiColorEditFlags_NoInputs |
                ImGuiColorEditFlags_NoLabel |
                ImGuiColorEditFlags_AlphaBar);

           
            ImGui::SameLine();
            ImGui::SetNextItemWidth(-1);
            ImGui::SliderFloat("Desaturation", &Desa, 0.0f, 1.0f, "%.2f");
        }
        ImGui::EndGroup();

        PointLightComp->SetLightColor(Color);
        PointLightComp->SetDesaturation(Desa);
    }
}


std::string PointLightCompDetailCustom::_GetClassName()
{
    return PointLightComponent::GetStaticClassName();
}

