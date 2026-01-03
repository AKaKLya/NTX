#include "ntxpch.h"
#include "Sampler.h"
#include "BindableCodex.h"

Sampler::Sampler()
{
    D3D11_SAMPLER_DESC samplerDesc = {};
    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.MipLODBias = 0.0f;
    samplerDesc.MaxAnisotropy = 1;
    samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    samplerDesc.BorderColor[0] = 0;
    samplerDesc.BorderColor[1] = 0;
    samplerDesc.BorderColor[2] = 0;
    samplerDesc.BorderColor[3] = 0;
    samplerDesc.MinLOD = 0;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

    GetDevice()->CreateSamplerState(&samplerDesc, &pSampler);
}

void Sampler::Bind()
{
    GetContext()->PSSetSamplers(0, 1, pSampler.GetAddressOf());
}

std::shared_ptr<Sampler> Sampler::Resolve()
{
	return Codex::Resolve<Sampler>();
}

std::string Sampler::GenerateUID()
{
	return typeid(Sampler).name();
}

std::string Sampler::GetUID() const noexcept
{
	return GenerateUID();
}