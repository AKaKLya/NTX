#include "ntxpch.h"
#include "StaticMesh.h"
#include "Graphics/Bindable/BindableBase.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include "Graphics/Bindable/Vertex.h"
#include "Core/Utilities/Math/Math.h"

StaticMesh::StaticMesh(DirectX::XMFLOAT3 material, float scale, const std::string& modelPath, const std::string& texPath
, const std::string& VSShader, const std::string& PSShader)
{
	namespace dx = DirectX;

	
	using Dvtx::VertexLayout;
	Dvtx::VertexBuffer vbuf(VertexLayout{}.Append(VertexLayout::Position3D).Append(VertexLayout::Normal).Append(VertexLayout::Texture2D));

	Assimp::Importer imp;
	const auto pModel = imp.ReadFile(modelPath, aiProcess_Triangulate | aiProcess_JoinIdenticalVertices);

	const auto pMesh = pModel->mMeshes[0];

	for (unsigned int i = 0; i < pMesh->mNumVertices; i++)
	{
		dx::XMFLOAT3 position = {pMesh->mVertices[i].x * scale,pMesh->mVertices[i].y * scale,pMesh->mVertices[i].z * scale};
		dx::XMFLOAT3 normal = { 0.0f, 1.0f, 0.0f };
		if (pMesh->HasNormals())
		{
			normal = *reinterpret_cast<dx::XMFLOAT3*>(&pMesh->mNormals[i]);
		}

		dx::XMFLOAT2 texcoord = { 0.0f, 0.0f }; // 默认值
		if (pMesh->HasTextureCoords(0))
		{
			texcoord.x = pMesh->mTextureCoords[0][i].x;
			texcoord.y = pMesh->mTextureCoords[0][i].y;
		}
		vbuf.EmplaceBack(position, normal, texcoord);
	}

	std::vector<unsigned short> indices;
	indices.reserve(pMesh->mNumFaces * 3);
	for (unsigned int i = 0; i < pMesh->mNumFaces; i++)
	{
		const auto& face = pMesh->mFaces[i];
		assert(face.mNumIndices == 3);
		indices.push_back(face.mIndices[0]);
		indices.push_back(face.mIndices[1]);
		indices.push_back(face.mIndices[2]);
	}

	AddBind(std::make_unique<VertexBuffer>( vbuf));

	AddBind(std::make_unique<IndexBuffer>( indices));

	auto pvs = std::make_unique<VertexShader>( VSShader);
	auto pvsbc = pvs->GetBytecode();
	AddBind(std::move(pvs));
	AddBind(std::make_unique<PixelShader>( PSShader));

	AddBind(std::make_unique<InputLayout>( vbuf.GetLayout(), pvsbc));

	AddBind(Topology::Resolve(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST));
	AddBind(std::make_unique<TransformCbuf>( *this));
	
	struct PSMaterialConstant
	{
		DirectX::XMFLOAT3 color{};
		float specularIntensity = 0.6f;
		float specularPower = 30.0f;
		float padding[3]{};
	} pmc;
	float R = RandomHelper::Float(0.1f,1.0f);
	float G = RandomHelper::Float(0.1f, 1.0f);
	float B = RandomHelper::Float(0.1f, 1.0f);
	pmc.color = {1.f,1.f,1.f};

	AddBind(std::make_unique<PixelConstantBuffer<PSMaterialConstant>>( pmc, 1u));
	AddBind(std::make_unique<Sampler>());
	AddBind(std::make_unique<Texture>(texPath));
	AddBind(std::make_unique<Stencil>(Stencil::Mode::Write));

	// ============ 创建描边效果的资源 ============

	// 使用相同的顶点和索引缓冲区
	outlineEffect.push_back(std::make_unique<VertexBuffer>(vbuf));
	outlineEffect.push_back(std::make_unique<IndexBuffer>(indices));

	// 使用简单的单色着色器
	auto outlineVS = std::make_unique<VertexShader>(VSShader);
	auto outlineVSbc = outlineVS->GetBytecode();
	outlineEffect.push_back(std::move(outlineVS));
	outlineEffect.push_back(std::make_unique<PixelShader>("shaders/SolidPS.cso"));

	// 边框颜色（红色）
	struct SolidColorBuffer
	{
		DirectX::XMFLOAT4 color = { 1.0f, 0.0f, 0.0f, 1.0f }; // 红色边框
	} scb;

	outlineEffect.push_back(std::make_unique<PixelConstantBuffer<SolidColorBuffer>>(scb, 1u));
	outlineEffect.push_back(std::make_unique<InputLayout>(vbuf.GetLayout(), outlineVSbc));
	outlineEffect.push_back(Topology::Resolve(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST));

	outlineEffect.push_back(std::make_unique<Texture>(texPath)); // 使用相同的纹理
	outlineEffect.push_back(std::make_unique<Sampler>()); // 使用相同的采样器
	// 添加TransformCbuf
	outlineEffect.push_back(std::make_unique<TransformCbuf>(*this));

	// 添加Mask模式的Stencil
	outlineEffect.push_back(std::make_unique<Stencil>(Stencil::Mode::Mask));
}

DirectX::XMMATRIX StaticMesh::GetTransformXM() const
{
	auto xf = DirectX::XMMatrixScaling(Scale.x, Scale.y, Scale.z) *
		DirectX::XMMatrixRotationRollPitchYaw(Rotation.x, Rotation.y, Rotation.z) *
		DirectX::XMMatrixTranslation(Position.x, Position.y, Position.z);

	// 当绘制描边时，稍微放大模型
	if (outlining)
	{
		xf = DirectX::XMMatrixScaling(1.03f, 1.03f, 1.03f) * xf;
	}

	return xf;
}

void StaticMesh::Draw() const
{
	for (auto& b : binds)
	{
		b->Bind();
	}

	Gfx->DrawIndexed(pIndexBuffer->GetCount());
}

void StaticMesh::SetPosition(DirectX::XMFLOAT3 Pos)
{
	Position = Pos;
}

void StaticMesh::SetRotation(DirectX::XMFLOAT3 Roa)
{
	Rotation = Roa;
}

void StaticMesh::SetScale(DirectX::XMFLOAT3 Sca)
{
	Scale = Sca;
}

void StaticMesh::DrawOutline()
{
	outlining = true;
	for (auto& b : outlineEffect)
	{
		b->Bind();
	}
	Gfx->DrawIndexed(pIndexBuffer->GetCount());
	outlining = false;
}
