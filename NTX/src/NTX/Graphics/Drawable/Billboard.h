#pragma once
#include "Drawable.h"
#include <string>
#include <DirectXMath.h>

class Billboard : public Drawable
{
public:
	Billboard(const std::string& texPath);
	virtual ~Billboard();

	virtual DirectX::XMMATRIX GetTransformXM() const override;
	virtual void Draw() const;

	void SetPosition(DirectX::XMFLOAT3 Pos);
	void SetRotation(DirectX::XMFLOAT3 Roa);
	void SetScale(DirectX::XMFLOAT3 Sca);
	void SetTexture(const std::string& texPath);
private:
	class Texture* pTexture = nullptr;
	DirectX::XMFLOAT3 Position;
	DirectX::XMFLOAT3 Rotation;
	DirectX::XMFLOAT3 Scale;
};

