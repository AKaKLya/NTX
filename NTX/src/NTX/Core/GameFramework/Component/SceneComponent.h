#pragma once
#include "ComponentBase.h"
#include <DirectXMath.h>

class SceneComponent : public ComponentBase
{
public:
	FRIEND_BODY
	CLASS_BODY(SceneComponent, ComponentBase)
	SceneComponent(AActor* Owner);
	virtual ~SceneComponent();

	//-------- Transform ---------//
	DirectX::XMFLOAT3 GetTranslation()	const	{ return Translation; }
	DirectX::XMFLOAT3 GetRotation()		const	{ return Rotation; }
	DirectX::XMFLOAT3 GetScale()		const	{ return Scale; }

	DirectX::XMFLOAT3& GetTranslationRef()		{ return Translation; }
	DirectX::XMFLOAT3& GetRotationRef()			{ return Rotation; }
	DirectX::XMFLOAT3& GetScaleRef()			{ return Scale; }

	void SetTranslation(const DirectX::XMFLOAT3& NewTranslation);
	void SetRotation(const DirectX::XMFLOAT3& NewRotation);
	void SetScale(const DirectX::XMFLOAT3& NewScale);

protected:
	DirectX::XMFLOAT3 Translation{0.0f,0.0f,0.0f};
	DirectX::XMFLOAT3 Rotation{0.0f,0.0f,0.0f};
	DirectX::XMFLOAT3 Scale{1.0f,1.0f,1.0f};
};

