#pragma once
#include "Bindable.h"
#include "Vertex.h"

class InputLayout : public Bindable
{
public:
    InputLayout(Dvtx::VertexLayout layout_in, ID3DBlob* pVertexShaderBytecode);
    void Bind() override;

	static std::shared_ptr<InputLayout> Resolve(const Dvtx::VertexLayout& layout, ID3DBlob* pVertexShaderBytecode);

	static std::string GenerateUID(const Dvtx::VertexLayout& layout, ID3DBlob* pVertexShaderBytecode = nullptr);

	std::string GetUID() const noexcept override;

protected:
	Dvtx::VertexLayout layout;

    ComPtr<ID3D11InputLayout> pInputLayout;
};
