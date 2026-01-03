#include "ntxpch.h"
#include "VertexShader.h"
#include <d3dcompiler.h>
#include "Graphics/Bindable/BindableCodex.h"

using namespace std::string_literals;

VertexShader::VertexShader(const std::string& path) : Path(path)
{
    auto Device = GetDevice();
    D3DReadFileToBlob(std::wstring{ Path.begin(),Path.end() }.c_str(), pBytecodeBlob.GetAddressOf());

    Device->CreateVertexShader(pBytecodeBlob->GetBufferPointer(), pBytecodeBlob->GetBufferSize(), nullptr,
                               pVertexShader.GetAddressOf());
}

void VertexShader::Bind()
{
    auto Context = GetContext();
    Context->VSSetShader(pVertexShader.Get(), nullptr, 0);
}

ID3DBlob* VertexShader::GetBytecode() const
{
    return pBytecodeBlob.Get();
}

std::shared_ptr<VertexShader> VertexShader::Resolve(const std::string& path)
{
    return Codex::Resolve<VertexShader>(path);
}

std::string VertexShader::GenerateUID(const std::string& path)
{
	return typeid(VertexShader).name() + "#"s + path;
}

std::string VertexShader::GetUID() const noexcept
{
	return GenerateUID(Path);
}
