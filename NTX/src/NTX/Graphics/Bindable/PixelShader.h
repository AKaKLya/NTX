#pragma once
#include "Bindable.h"
#include <string>


class PixelShader : public Bindable
{
public:
    PixelShader(const std::string& path);
    void Bind() override;
	static std::shared_ptr<PixelShader> Resolve(const std::string& path);
	static std::string GenerateUID(const std::string& path);
	std::string GetUID() const noexcept override;
protected:
	std::string path;
    ComPtr<ID3D11PixelShader> pPixelShader;
};
