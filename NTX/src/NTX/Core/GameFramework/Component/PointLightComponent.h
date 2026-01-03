#pragma once
#include "ComponentBase.h"
#include <DirectXMath.h>
#include "Graphics/Bindable/ConstantBuffers.h"
#include "LightBaseComponent.h"

class PointLightComponent : public LightBaseComponent
{
public:
	FRIEND_BODY
	CLASS_BODY(PointLightComponent, LightBaseComponent)
public:
	PointLightComponent(AActor* owner);
	virtual ~PointLightComponent();
	virtual void BeginPlay();
	virtual void BeginLight();
	virtual void OnDestroy() override;

	struct PointLightCBuf
	{
		DirectX::XMFLOAT4 LightColor;
		DirectX::XMFLOAT3 LightPos;
		float Desaturation;
	};

	void SetLightColor(DirectX::XMFLOAT4 Color);
	void SetDesaturation(float Desa);

	DirectX::XMFLOAT4 GetLightColor() { return CBData.LightColor; }
	float GetDesaturation() { return CBData.Desaturation; }

protected:
	PointLightCBuf CBData;
	PixelConstantBuffer<PointLightCBuf> cbuf;
};

