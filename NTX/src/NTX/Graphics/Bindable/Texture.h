#pragma once
#include "Bindable.h"
#include <string>


class Texture : public Bindable
{
public:
    Texture(const std::string& path, UINT slot = 0);
    void Bind() override;
    void LoadTexture(const std::string& path, UINT slot = 0);
    ID3D11ShaderResourceView* GetShaderResourceView() const
    {
        return pTextureView.Get();
    }

	static std::shared_ptr<Texture> Resolve(const std::string& path, UINT slot = 0);
	static std::string GenerateUID(const std::string& path, UINT slot = 0);
	std::string GetUID() const noexcept override;

protected:
    std::string path;
    UINT slot;
    ComPtr<ID3D11ShaderResourceView> pTextureView;
};
