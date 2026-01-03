#include "ntxpch.h"
#include "PointLightComponent.h"
#include "Core/GameFramework/GameScene.h"

PointLightComponent::PointLightComponent(AActor* owner) : LightBaseComponent(owner)
{
	CBData =
	{
		{1.0f, 1.0f,1.0f, 1.0f},
		{0.0f,0.0f,0.0f},
		{1}
	};
}

PointLightComponent::~PointLightComponent()
{
	
}

void PointLightComponent::BeginPlay()
{
	GetScene()->AddBeginLight(this);
}

void PointLightComponent::BeginLight()
{
	CBData.LightPos = GetLocation();
	cbuf.Update(CBData);
	cbuf.Bind();
}

void PointLightComponent::OnDestroy()
{
	PointLightCBuf CBData_Zero{};
	CBData_Zero.Desaturation = 1.0f;
	cbuf.Update(CBData_Zero);
	cbuf.Bind();
	GetScene()->RemoveLight(this);
}


void PointLightComponent::SetLightColor(DirectX::XMFLOAT4 Color)
{
	CBData.LightColor = Color;
}

void PointLightComponent::SetDesaturation(float Desa)
{
	CBData.Desaturation = Desa;
}
