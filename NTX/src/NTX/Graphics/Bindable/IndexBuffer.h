#pragma once
#include "Bindable.h"


class IndexBuffer : public Bindable
{
public:
    IndexBuffer(const std::vector<USHORT>& Indexs);
    IndexBuffer(std::string tag, const std::vector<unsigned short>& indices);
    void Bind() override;
    UINT GetCount() const;

	static std::shared_ptr<IndexBuffer> Resolve(const std::string& tag,const std::vector<unsigned short>& indices);

	template<typename...Ignore>
	static std::string GenerateUID(const std::string& tag, Ignore&&...ignore)
	{
		return GenerateUID_(tag);
	}

	std::string GetUID() const noexcept override;

private:
	static std::string GenerateUID_(const std::string& tag);

protected:
	std::string tag;
    UINT Count;
    ComPtr<ID3D11Buffer> pIndexBuffer;
};
