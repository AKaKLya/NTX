#pragma once
#include "../Graphics.h"


class Bindable
{
public:
    Bindable();
    virtual ~Bindable() = default;
    virtual void Bind() = 0;

	virtual std::string GetUID() const noexcept
	{
		assert(false);
		return "";
	}
protected:
    static Graphics* GetGfx();
    static ID3D11Device* GetDevice();
    static ID3D11DeviceContext* GetContext();
};
