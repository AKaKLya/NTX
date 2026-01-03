#include "ntxpch.h"
#include "Billboard.h"
#include "Graphics/Bindable/BindableBase.h"


Billboard::Billboard(const std::string& texPath)
{
	namespace dx = DirectX;


	using Dvtx::VertexLayout;
	Dvtx::VertexBuffer vbuf(VertexLayout{}.Append(VertexLayout::Position3D).Append(VertexLayout::Texture2D));
	vbuf.EmplaceBack(dx::XMFLOAT3(-1.0f, -1.0f, 0.0f), dx::XMFLOAT2(0.0f, 1.0f)); // 左下
	vbuf.EmplaceBack(dx::XMFLOAT3(1.0f, -1.0f, 0.0f), dx::XMFLOAT2(1.0f, 1.0f)); // 右下
	vbuf.EmplaceBack(dx::XMFLOAT3(1.0f, 1.0f, 0.0f), dx::XMFLOAT2(1.0f, 0.0f)); // 右上
	vbuf.EmplaceBack(dx::XMFLOAT3(-1.0f, 1.0f, 0.0f), dx::XMFLOAT2(0.0f, 0.0f)); // 左上

	std::vector<unsigned short> indices = {
		0, 1, 2,  // 第一个三角形
		0, 2, 3   // 第二个三角形
	};

	AddBind(std::make_unique<VertexBuffer>(vbuf));

	AddBind(std::make_shared<IndexBuffer>(indices));

	auto pvs = std::make_unique<VertexShader>("shaders/TextureVS.cso");
	auto pvsbc = pvs->GetBytecode();
	AddBind(std::move(pvs));
	AddBind(std::make_unique<PixelShader>("shaders/TexturePS.cso"));

	AddBind(std::make_unique<InputLayout>(vbuf.GetLayout(), pvsbc));

	AddBind(std::make_unique<Topology>(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST));

	AddBind(std::make_unique<TransformCbuf>(*this));

	AddBind(std::make_unique<Sampler>());

	AddBind(std::make_unique<Stencil>(Stencil::Mode::Write));
	pTexture = (Texture*)AddBind(std::make_unique<Texture>(texPath));
}

Billboard::~Billboard()
{
}

DirectX::XMMATRIX Billboard::GetTransformXM() const
{
	return DirectX::XMMatrixScaling(Scale.x, Scale.y, Scale.z) *
		DirectX::XMMatrixRotationRollPitchYaw(Rotation.x, Rotation.y, Rotation.z) *
		DirectX::XMMatrixTranslation(Position.x, Position.y, Position.z);
}


void Billboard::Draw() const
{
	for (auto& b : binds)
	{
		b->Bind();
	}

	Gfx->DrawIndexed(pIndexBuffer->GetCount());
}

void Billboard::SetPosition(DirectX::XMFLOAT3 Pos)
{
	Position = Pos;
}

void Billboard::SetRotation(DirectX::XMFLOAT3 Roa)
{
	Rotation = Roa;
}

void Billboard::SetScale(DirectX::XMFLOAT3 Sca)
{
	Scale = Sca;
}

void Billboard::SetTexture(const std::string& texPath)
{
	pTexture->LoadTexture(texPath);
}



