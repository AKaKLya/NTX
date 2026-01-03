#include "ntxpch.h"
#include "SceneCompDetailCustom.h"
#include "Core/GameFramework/Component/SceneComponent.h"
#include "UI/DetailCustomizations/DetailCustomLibrary.h"

SceneCompDetailCustom::SceneCompDetailCustom()
{
}

void SceneCompDetailCustom::Register(ComponentBase* component)
{
    using namespace DirectX;
    SceneComponent* SceneComp = static_cast<SceneComponent*>(component);
    if (SceneComp)
    {
        DirectX::XMFLOAT3 Translation = SceneComp->GetTranslation();
        DetailCustomLibrary::DrawVec3Control("Location", Translation, "%0.1f");
        SceneComp->SetTranslation(Translation);

        XMFLOAT3 RotationRadians = SceneComp->GetRotation();
        XMFLOAT3 RotationDegrees = 
            XMFLOAT3(XMConvertToDegrees(RotationRadians.x),XMConvertToDegrees(RotationRadians.y),XMConvertToDegrees(RotationRadians.z));
        
        DetailCustomLibrary::DrawVec3Control("Rotation", RotationDegrees,"%0.1f");
        XMFLOAT3 NewRotationRadians = 
            XMFLOAT3(XMConvertToRadians(RotationDegrees.x),XMConvertToRadians(RotationDegrees.y),XMConvertToRadians(RotationDegrees.z));
        SceneComp->SetRotation(NewRotationRadians);

        DirectX::XMFLOAT3 Scale = SceneComp->GetScale();
        DetailCustomLibrary::DrawVec3Control("Scale", Scale, "%0.1f",1.0f);
        SceneComp->SetScale(Scale);
    }
}

std::string SceneCompDetailCustom::_GetClassName()
{
    return SceneComponent::GetStaticClassName();
}
