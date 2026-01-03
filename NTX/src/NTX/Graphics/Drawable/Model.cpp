#include "ntxpch.h"
#include "Model.h"
#include "Graphics/Bindable/BindableBase.h"

Mesh::Mesh(std::vector<std::shared_ptr<Bindable>> bindPtrs)
{
	AddBind(Topology::Resolve(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST));
	for (auto& pb : bindPtrs)
	{
		AddBind(std::move(pb));
	}

	AddBind(std::make_shared<TransformCbuf>(*this));
}

void Mesh::Draw(DirectX::FXMMATRIX accumulatedTransform) const
{
	DirectX::XMStoreFloat4x4(&transform, accumulatedTransform);
	Drawable::Draw();
}

DirectX::XMMATRIX Mesh::GetTransformXM() const noexcept
{
	return DirectX::XMLoadFloat4x4(&transform);
}

Node::Node(std::vector<Mesh*> meshPtrs, const DirectX::XMMATRIX& transform)
	: meshPtrs(std::move(meshPtrs))
{
	DirectX::XMStoreFloat4x4(&this->transform, transform);
}

void Node::Draw(DirectX::FXMMATRIX accumulatedTransform) const
{
	const auto built = DirectX::XMLoadFloat4x4(&transform) * accumulatedTransform;
	for (const auto pm : meshPtrs)
	{
		pm->Draw(built);
	}

	for (const auto& pc : childPtrs)
	{
		pc->Draw(built);
	}
}

void Node::AddChild(std::unique_ptr<Node> pChild)
{
	assert(pChild);
	childPtrs.push_back(std::move(pChild));
}

Model::Model(const std::string fileName)
{
	Assimp::Importer imp;
	const auto pScene = imp.ReadFile(fileName.c_str(), aiProcess_Triangulate | aiProcess_JoinIdenticalVertices);

	for (size_t i = 0; i < pScene->mNumMeshes; i++)
	{
		meshPtrs.push_back(ParseMesh(*pScene->mMeshes[i], pScene->mMaterials));
	}

	pRoot = ParseNode(*pScene->mRootNode);
}

std::unique_ptr<Mesh> Model::ParseMesh(const aiMesh& mesh, const aiMaterial* const* pMaterials)
{
	namespace dx = DirectX;
	using Dvtx::VertexLayout;

	Dvtx::VertexBuffer vbuf(std::move(VertexLayout{}
		.Append(VertexLayout::Position3D)
		.Append(VertexLayout::Normal)
		.Append(VertexLayout::Texture2D)));

	

	for (unsigned int i = 0; i < mesh.mNumVertices; i++)
	{
		vbuf.EmplaceBack(*reinterpret_cast<dx::XMFLOAT3*>(&mesh.mVertices[i]), 
			*reinterpret_cast<dx::XMFLOAT3*>(&mesh.mNormals[i]),
			*reinterpret_cast<dx::XMFLOAT2*>(&mesh.mTextureCoords[0][i]));
	}

	std::vector<unsigned short> indices;
	indices.reserve(mesh.mNumFaces * 3);
	for (unsigned int i = 0; i < mesh.mNumFaces; i++)
	{
		const auto& face = mesh.mFaces[i];
		assert(face.mNumIndices == 3);
		indices.push_back(face.mIndices[0]);
		indices.push_back(face.mIndices[1]);
		indices.push_back(face.mIndices[2]);
	}

	std::vector<std::shared_ptr<Bindable>> bindablePtrs;
	using namespace std::string_literals;
	std::string base = "assets\\models\\tex\\"s;

	bool hasSpecularMap = false;
	if (mesh.mMaterialIndex >= 0)
	{
		bindablePtrs.push_back(Sampler::Resolve());
		using namespace std::string_literals;
		auto& material = *pMaterials[mesh.mMaterialIndex];
		aiString texFileName;
		material.GetTexture(aiTextureType_DIFFUSE, 0, &texFileName);

		bindablePtrs.push_back(Texture::Resolve(base + texFileName.C_Str()));

		if (material.GetTexture(aiTextureType_SPECULAR, 0, &texFileName) == aiReturn_SUCCESS)
		{
			bindablePtrs.push_back(Texture::Resolve(base + texFileName.C_Str(), 1));
			hasSpecularMap = true;
		}
	}

	auto meshTag = base + "%" + mesh.mName.C_Str();

	bindablePtrs.push_back(VertexBuffer::Resolve(meshTag, vbuf));

	bindablePtrs.push_back(IndexBuffer::Resolve(meshTag, indices));
	

	auto pvs = VertexShader::Resolve( "shaders/PhongVS.cso");
	auto pvsbc = static_cast<VertexShader&>(*pvs).GetBytecode();


	bindablePtrs.push_back(std::move(pvs));

	bindablePtrs.push_back(InputLayout::Resolve(vbuf.GetLayout(), pvsbc));

	if (hasSpecularMap)
	{
		
		bindablePtrs.push_back(PixelShader::Resolve("shaders/PhongPSSpecMap.cso"));
	}
	else
	{
		struct PSMaterialConstant
		{
			DirectX::XMFLOAT3 color = { 0.6f,0.6f,0.8f };
			float specularIntensity = 1.6f;
			float specularPower = 50.0f;
			float padding[3]{0};
		} pmc;

		bindablePtrs.push_back(std::make_shared<PixelConstantBuffer<PSMaterialConstant>>(pmc, 1u));
		bindablePtrs.push_back(PixelShader::Resolve("shaders/PhongPS.cso"));
	}

	return std::make_unique<Mesh>(std::move(bindablePtrs));
}

std::unique_ptr<Node> Model::ParseNode(const aiNode& node)
{
	namespace dx = DirectX;
	const auto transform = dx::XMMatrixTranspose(dx::XMLoadFloat4x4(reinterpret_cast<const dx::XMFLOAT4X4*>(&node.mTransformation)));

	std::vector<Mesh*> curMeshPtrs;
	curMeshPtrs.reserve(node.mNumMeshes);
	for (size_t i = 0; i < node.mNumMeshes; i++)
	{
		const auto meshIdx = node.mMeshes[i];
		curMeshPtrs.push_back(meshPtrs.at(meshIdx).get());
	}

	auto pNode = std::make_unique<Node>(std::move(curMeshPtrs), transform);
	for (size_t i = 0; i < node.mNumChildren; i++)
	{
		pNode->AddChild(ParseNode(*node.mChildren[i]));
	}

	return pNode;
}

void Model::Draw(DirectX::FXMMATRIX transform) const
{
	pRoot->Draw(transform);
}