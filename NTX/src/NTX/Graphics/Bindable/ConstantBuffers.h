#pragma once
#include "Bindable.h"
#include "BindableCodex.h"

template <class T>
class ConstantBuffer : public Bindable
{
public:
    void Update(const T& consts)
    {
        auto Context = GetContext();
        D3D11_MAPPED_SUBRESOURCE Msr{};

        Context->Map(pConstantBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &Msr);
        memcpy(Msr.pData, &consts, sizeof(consts));

        Context->Unmap(pConstantBuffer.Get(), 0);
    }

    ConstantBuffer(const T& consts, UINT slot = 0) : slot(slot)
    {
        auto Device = GetDevice();
        D3D11_BUFFER_DESC Desc{};
        Desc.ByteWidth = sizeof(consts);
        Desc.Usage = D3D11_USAGE_DYNAMIC;
        Desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        Desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        Desc.MiscFlags = 0;
        Desc.StructureByteStride = 0;

        D3D11_SUBRESOURCE_DATA Data{};
        Data.pSysMem = &consts;
        Device->CreateBuffer(&Desc, &Data, pConstantBuffer.GetAddressOf());
    }

    ConstantBuffer(UINT slot = 0) : slot(slot)
    {
        auto Device = GetDevice();
        D3D11_BUFFER_DESC Desc{};
        Desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        Desc.Usage = D3D11_USAGE_DYNAMIC;
        Desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        Desc.MiscFlags = 0u;
        Desc.ByteWidth = sizeof(T);
        Desc.StructureByteStride = 0u;
        Device->CreateBuffer(&Desc, nullptr, &pConstantBuffer);
    }

protected:
    ComPtr<ID3D11Buffer> pConstantBuffer;
    UINT slot;
};

template <class T>
class VertexConstantBuffer : public ConstantBuffer<T>
{
    using ConstantBuffer<T>::pConstantBuffer;
    using Bindable::GetContext;
    using ConstantBuffer<T>::slot;

public:
    using ConstantBuffer<T>::ConstantBuffer;

    void Bind() override
    {
        GetContext()->VSSetConstantBuffers(slot, 1u, pConstantBuffer.GetAddressOf());
    }

	static std::shared_ptr<VertexConstantBuffer> Resolve(const T& consts, UINT slot = 0)
	{
		return Codex::Resolve<VertexConstantBuffer>(consts, slot);
	}

	static std::shared_ptr<VertexConstantBuffer> Resolve(UINT slot = 0)
	{
		return Codex::Resolve<VertexConstantBuffer>(slot);
	}

	static std::string GenerateUID(const T&, UINT slot)
	{
		return GenerateUID(slot);
	}

	static std::string GenerateUID(UINT slot = 0)
	{
		using namespace std::string_literals;
		return typeid(VertexConstantBuffer).name() + "#"s + std::to_string(slot);
	}

	std::string GetUID() const noexcept override
	{
		return  GenerateUID(slot);
	}
};

template <typename T>
class PixelConstantBuffer : public ConstantBuffer<T>
{
    using ConstantBuffer<T>::pConstantBuffer;
    using Bindable::GetContext;
    using ConstantBuffer<T>::slot;

public:
    using ConstantBuffer<T>::ConstantBuffer;

    void Bind() override
    {
        GetContext()->PSSetConstantBuffers(slot, 1u, pConstantBuffer.GetAddressOf());
    }


	static std::shared_ptr<PixelConstantBuffer> Resolve(const T& consts, UINT slot = 0)
	{
		return Codex::Resolve<PixelConstantBuffer>(consts, slot);
	}

	static std::shared_ptr<PixelConstantBuffer> Resolve(UINT slot = 0)
	{
		return Codex::Resolve<PixelConstantBuffer>(slot);
	}

	static std::string GenerateUID(const T&, UINT slot)
	{
		return GenerateUID(slot);
	}

	static std::string GenerateUID(UINT slot = 0)
	{
		using namespace std::string_literals;
		return typeid(PixelConstantBuffer).name() + "#"s + std::to_string(slot);
	}

	std::string GetUID() const noexcept override
	{
		return GenerateUID(slot);
	}
};
