#include "ntxpch.h"
#include "SceneComponent.h"

SceneComponent::SceneComponent(AActor* Owner):ComponentBase(Owner)
{
}

SceneComponent::~SceneComponent()
{
}

void SceneComponent::SetTranslation(const DirectX::XMFLOAT3& NewTranslation)
{
	Translation = NewTranslation;
}

void SceneComponent::SetRotation(const DirectX::XMFLOAT3& NewRotation)
{
	Rotation = NewRotation;
}

void SceneComponent::SetScale(const DirectX::XMFLOAT3& NewScale)
{
	Scale = NewScale;
}