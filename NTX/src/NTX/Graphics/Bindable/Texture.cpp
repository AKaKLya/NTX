#include "ntxpch.h"
#include "Texture.h"
#include <WICTextureLoader.h>
#include "BindableCodex.h"

Texture::Texture(const std::string& path, UINT slot) : slot(slot), path(path)
{
	LoadTexture(path,slot);
}

void Texture::Bind()
{
    auto context = GetContext();
    context->PSSetShaderResources(slot, 1, pTextureView.GetAddressOf());
}

void Texture::LoadTexture(const std::string& path, UINT slot)
{
	auto device = GetDevice();
	//  DirectX::CreateWICTextureFromFile(device, path.c_str(), nullptr, pTextureView.GetAddressOf());

	DirectX::CreateWICTextureFromFileEx(device, std::wstring(path.begin(), path.end()).c_str(), 0, D3D11_USAGE_DEFAULT,
		D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET, 0, D3D11_RESOURCE_MISC_GENERATE_MIPS,
		DirectX::WIC_LOADER_DEFAULT, nullptr, pTextureView.GetAddressOf());

	GetContext()->GenerateMips(pTextureView.Get());
}

std::shared_ptr<Texture> Texture::Resolve(const std::string& path, UINT slot)
{
	return Codex::Resolve<Texture>(path, slot);
}

std::string Texture::GenerateUID(const std::string& path, UINT slot)
{
	using namespace std::string_literals;
	return typeid(Texture).name() + "#"s + path + "#" + std::to_string(slot);
}

std::string Texture::GetUID() const noexcept
{
	return GenerateUID(path, slot);
}