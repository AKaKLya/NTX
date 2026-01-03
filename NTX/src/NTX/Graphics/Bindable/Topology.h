#pragma once
#include "Bindable.h"


class Topology : public Bindable
{
public:
    Topology(D3D11_PRIMITIVE_TOPOLOGY type);
    void Bind() override;

	static std::shared_ptr<Topology> Resolve(D3D11_PRIMITIVE_TOPOLOGY type);
	static std::string GenerateUID(D3D11_PRIMITIVE_TOPOLOGY type);
	std::string GetUID() const noexcept override;
protected:
    D3D11_PRIMITIVE_TOPOLOGY Type;
};
