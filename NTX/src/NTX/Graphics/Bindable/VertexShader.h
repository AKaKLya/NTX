#pragma once
#include "Bindable.h"
#include <string>


class VertexShader : public Bindable
{
public:
    VertexShader(const std::string& path);
    void Bind() override;
    ID3DBlob* GetBytecode() const;

	static std::shared_ptr<VertexShader> Resolve(const std::string& path);
	static std::string GenerateUID(const std::string& path);
	std::string GetUID() const noexcept override;

protected:
    std::string Path;
    ComPtr<ID3D11VertexShader> pVertexShader;
    ComPtr<ID3DBlob> pBytecodeBlob;
};
