#include "ntxpch.h"
#include "PixelShader.h"
#include <d3dcompiler.h>
#include "BindableCodex.h"

PixelShader::PixelShader(const std::string& path) : path(path)
{
    auto Device = GetDevice();
    ComPtr<ID3DBlob> Blob;
    D3DReadFileToBlob(std::wstring{ path.begin(),path.end() }.c_str(), Blob.GetAddressOf());
    Device->CreatePixelShader(Blob->GetBufferPointer(), Blob->GetBufferSize(), nullptr, pPixelShader.GetAddressOf());
}

void PixelShader::Bind()
{
    auto Context = GetContext();
    Context->PSSetShader(pPixelShader.Get(), nullptr, 0);
}

std::shared_ptr<PixelShader> PixelShader::Resolve( const std::string& path)
{
	return Codex::Resolve<PixelShader>(path);
}

std::string PixelShader::GenerateUID(const std::string& path)
{
	using namespace std::string_literals;
	return typeid(PixelShader).name() + "#"s + path;
}

std::string PixelShader::GetUID() const noexcept
{
	return GenerateUID(path);
}