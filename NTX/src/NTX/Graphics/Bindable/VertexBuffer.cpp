#include "ntxpch.h"
#include "VertexBuffer.h"
#include "BindableCodex.h"

VertexBuffer::VertexBuffer(const Dvtx::VertexBuffer& vbuf) : VertexBuffer("?", vbuf)
{
}

VertexBuffer::VertexBuffer(const std::string& tag, const Dvtx::VertexBuffer& vbuf) 
	: stride(static_cast<UINT>(vbuf.GetLayout().Size())),tag(tag)
{
	D3D11_BUFFER_DESC bd = {};
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.CPUAccessFlags = 0u;
	bd.MiscFlags = 0u;
	bd.ByteWidth = static_cast<UINT>(vbuf.SizeBytes());
	bd.StructureByteStride = stride;
	D3D11_SUBRESOURCE_DATA sd = {};
	sd.pSysMem = vbuf.GetData();
	GetDevice()->CreateBuffer(&bd, &sd, &pVertexBuffer);
}

void VertexBuffer::Bind()
{
    constexpr UINT offset = 0u;
    GetContext()->IASetVertexBuffers(0u, 1u, pVertexBuffer.GetAddressOf(), &stride, &offset);
}


std::shared_ptr<VertexBuffer> VertexBuffer::Resolve( const std::string& tag,
	const Dvtx::VertexBuffer& vbuf)
{
	assert(tag != "?");
	return Codex::Resolve<VertexBuffer>(tag, vbuf);
}

std::string VertexBuffer::GenerateUID_(const std::string& tag)
{
	using namespace std::string_literals;
	return typeid(VertexBuffer).name() + "#"s + tag;
}

std::string VertexBuffer::GetUID() const noexcept
{
	return GenerateUID(tag);
}