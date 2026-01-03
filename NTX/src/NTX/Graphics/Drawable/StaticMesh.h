#pragma once

#include "Drawable.h"
#include "Graphics/Bindable/Bindable.h"
#include <string>

class StaticMesh : public Drawable
{
public:
	StaticMesh(DirectX::XMFLOAT3 material = { 1.f,1.f,1.f }, float scale = 1.0f, 
		const std::string& modelPath = "assets\\models\\suzanne.obj",const std::string& texPath = "assets\\tex\\Ramp.png"
	,const std::string& VSShader = "shaders/PhongVSBase.cso",const std::string& PSShader = "shaders/PhongPSBase.cso");

	virtual DirectX::XMMATRIX GetTransformXM() const override;

	virtual void Draw() const;
	void SetPosition(DirectX::XMFLOAT3 Pos);
	void SetRotation(DirectX::XMFLOAT3 Roa);
	void SetScale(DirectX::XMFLOAT3 Sca);

	void DrawOutline();
	std::vector<std::shared_ptr<Bindable>> outlineEffect;
	bool outlining = false;
protected:
	DirectX::XMFLOAT3 Position;
	DirectX::XMFLOAT3 Rotation;
	DirectX::XMFLOAT3 Scale;
};