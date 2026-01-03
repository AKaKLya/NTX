#pragma once
#include "Bindable.h"
#include <vector>
#include "Vertex.h"


class VertexBuffer : public Bindable
{
public:
    VertexBuffer(const std::string& tag, const Dvtx::VertexBuffer& vbuf);
	VertexBuffer(const Dvtx::VertexBuffer& vbuf);

    void Bind() override;

	static std::shared_ptr<VertexBuffer> Resolve( const std::string& tag,const Dvtx::VertexBuffer& vbuf);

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
    UINT stride;
    ComPtr<ID3D11Buffer> pVertexBuffer;
};
