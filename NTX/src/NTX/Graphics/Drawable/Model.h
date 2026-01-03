#pragma once
#include "Drawable.h"
#include "Graphics/Bindable/Bindable.h"
#include "Graphics/Bindable/Vertex.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class Mesh : public Drawable
{
public:
	Mesh(std::vector<std::shared_ptr<Bindable>> bindPtrs);

	void Draw(DirectX::FXMMATRIX accumulatedTransform) const;

	DirectX::XMMATRIX GetTransformXM() const noexcept override;
private:
	mutable DirectX::XMFLOAT4X4 transform;
};

class Node
{
	friend class Model;
public:
	Node(std::vector<Mesh*> meshPtrs, const DirectX::XMMATRIX& transform);
	void Draw(DirectX::FXMMATRIX accumulatedTransform) const;

private:
	void AddChild(std::unique_ptr<Node> pChild);

private:
	std::vector<std::unique_ptr<Node>> childPtrs;
	std::vector<Mesh*> meshPtrs;
	DirectX::XMFLOAT4X4 transform;
};

class Model
{
public:
	Model(const std::string fileName);

	static std::unique_ptr<Mesh> ParseMesh(const aiMesh& mesh, const aiMaterial* const* pMaterials);

	std::unique_ptr<Node> ParseNode(const aiNode& node);
	void Draw(DirectX::FXMMATRIX transform) const;
private:
	std::unique_ptr<Node> pRoot;
	std::vector<std::unique_ptr<Mesh>> meshPtrs;
};