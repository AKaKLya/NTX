#pragma once
#include "Bindable.h"


class Sampler : public Bindable
{
public:
    Sampler();
    void Bind() override;

	static std::shared_ptr<Sampler> Resolve();
	static std::string GenerateUID();
	std::string GetUID() const noexcept override;

private:
    ComPtr<ID3D11SamplerState> pSampler;
};
