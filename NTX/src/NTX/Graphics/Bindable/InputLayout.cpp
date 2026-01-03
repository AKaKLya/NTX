#include "ntxpch.h"
#include "InputLayout.h"
#include "BindableCodex.h"
#include "Vertex.h"

InputLayout::InputLayout(Dvtx::VertexLayout layout_in, ID3DBlob* pVertexShaderBytecode) : layout(std::move(layout_in))
{
    const auto d3dLayout = layout.GetD3DLayout();
    auto Device = GetDevice();
    Device->CreateInputLayout(d3dLayout.data(), static_cast<UINT>(d3dLayout.size()),
                              pVertexShaderBytecode->GetBufferPointer(), pVertexShaderBytecode->GetBufferSize(),
                              pInputLayout.GetAddressOf());
}

void InputLayout::Bind()
{
    auto Context = GetContext();
    Context->IASetInputLayout(pInputLayout.Get());
}


std::shared_ptr<InputLayout> InputLayout::Resolve(const Dvtx::VertexLayout& layout, ID3DBlob* pVertexShaderBytecode)
{
	return Codex::Resolve<InputLayout>(layout, pVertexShaderBytecode);
}

std::string InputLayout::GenerateUID(const Dvtx::VertexLayout& layout, ID3DBlob* pVertexShaderBytecode)
{
	using namespace std::string_literals;
	return typeid(InputLayout).name() + "#"s + layout.GetCode();
}

std::string InputLayout::GetUID() const noexcept
{
	return GenerateUID(layout);
}