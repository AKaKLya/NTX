#include "ntxpch.h"
#include "IndexBuffer.h"
#include "BindableCodex.h"

IndexBuffer::IndexBuffer(const std::vector<USHORT>& Indexs):IndexBuffer("?", Indexs)
{
}

IndexBuffer::IndexBuffer(std::string tag, const std::vector<USHORT>& Indexs) : Count((UINT)Indexs.size()), tag(tag)
{
    auto Device = GetDevice();

    D3D11_BUFFER_DESC Desc{};
    Desc.ByteWidth = static_cast<UINT>(Count * sizeof(USHORT));
    Desc.Usage = D3D11_USAGE_DEFAULT;
    Desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    Desc.CPUAccessFlags = 0;
    Desc.MiscFlags = 0;
    Desc.StructureByteStride = sizeof(USHORT);

    D3D11_SUBRESOURCE_DATA Data{};
    Data.pSysMem = Indexs.data();
    Device->CreateBuffer(&Desc, &Data, pIndexBuffer.GetAddressOf());
}

void IndexBuffer::Bind()
{
    auto Context = GetContext();
    Context->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);
}

UINT IndexBuffer::GetCount() const
{
    return Count;
}


std::shared_ptr<IndexBuffer> IndexBuffer::Resolve(const std::string& tag,const std::vector<unsigned short>& indices)
{
    assert(tag != "?");
	return Codex::Resolve<IndexBuffer>(tag, indices);
}

std::string IndexBuffer::GenerateUID_(const std::string& tag)
{
	using namespace std::string_literals;
	return typeid(IndexBuffer).name() + "#"s + tag;
}

std::string IndexBuffer::GetUID() const noexcept
{
	return GenerateUID_(tag);
}