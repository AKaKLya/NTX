#include "ntxpch.h"
#include "Actor.h"
#include "GameScene.h"
#include "Component/SceneComponent.h"

AActor::AActor()
{
    std::unique_ptr<SceneComponent> SceneComp = std::make_unique<SceneComponent>(this);
    SetRootComponent(std::move(SceneComp));
}

AActor::~AActor()
{
	for (auto& component : Components)
	{
		component->OnDestroy();
	}
}

void AActor::BeginPlay()
{
    for (auto& component : Components)
    {
        component->BeginPlay();
    }
}

void AActor::Tick(float DeltaTime)
{
    for (auto& component : Components)
    {
        component->Tick(DeltaTime);
    }
}

void AActor::OnRenderer(float DeltaTime)
{
    for(auto& component : Components)
    {
        component->OnRenderer(DeltaTime);
	}
}

void AActor::PhysicsTick(float DeltaTime)
{
    for (auto& component : Components)
    {
        component->PhysicsTick(DeltaTime);
    }
}

std::vector<ComponentBase*> AActor::GetAllComponents()
{
    std::vector<ComponentBase*> RComponents;
    for(auto& component : Components)
	{
        RComponents.push_back(component.get());
	}
    return RComponents;
}

SceneComponent* AActor::GetRootComponent()
{
    return RootComponent.get();
}

//---------Transform----------//
void AActor::SetLocation(DirectX::XMFLOAT3 Pos)
{
    RootComponent->SetTranslation(Pos);
}

void AActor::SetRotation(DirectX::XMFLOAT3 Rot)
{
    RootComponent->SetRotation(Rot);
}

void AActor::SetScale(DirectX::XMFLOAT3 Sca)
{
    RootComponent->SetScale(Sca);
}

DirectX::XMFLOAT3 AActor::GetLocation() const
{
    return RootComponent->GetTranslationRef();
}

DirectX::XMFLOAT3 AActor::GetRotation() const
{
    return RootComponent->GetRotationRef();
}

DirectX::XMFLOAT3 AActor::GetScale() const
{
    return RootComponent->GetScaleRef();
}

DirectX::XMFLOAT3& AActor::GetLocationRef()
{
    return RootComponent->GetTranslationRef();
}

DirectX::XMFLOAT3& AActor::GetRotationRef()
{
    return RootComponent->GetRotationRef();
}

DirectX::XMFLOAT3& AActor::GetScaleRef()
{
    return RootComponent->GetScaleRef();
}

//---------Transform----------//

void AActor::SetRootComponent(std::unique_ptr<SceneComponent> NewRootComponent)
{
    if (NewRootComponent == nullptr || NewRootComponent->GetOwner() != this) { return; }

    if (RootComponent == NewRootComponent) { return; }

    SceneComponent* OldRootComponent = RootComponent.get();

    RootComponent = std::move(NewRootComponent);

}

void AActor::RemoveComponent(ComponentBase* ToRemove)
{
    Components.erase(std::remove_if(Components.begin(), Components.end(), 
    [ToRemove](const std::unique_ptr<ComponentBase>& Comp) 
    {
        if (Comp.get() == ToRemove)
        {
            ToRemove->OnDestroy();
        }
        return Comp.get() == ToRemove; 
    }), Components.end());
}


