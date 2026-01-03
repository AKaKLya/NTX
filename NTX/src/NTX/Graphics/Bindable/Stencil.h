#pragma once
#include "Bindable.h"


class Stencil : public Bindable
{
public:
	enum class Mode
	{
		Off,
		Write,
		Mask
	};
	Stencil(Mode mode)
	{
		D3D11_DEPTH_STENCIL_DESC dsDesc = CD3D11_DEPTH_STENCIL_DESC{ CD3D11_DEFAULT{} };

		if (mode == Mode::Write)
		{
			dsDesc.StencilEnable = TRUE;
			dsDesc.StencilWriteMask = 0xFF;
			dsDesc.FrontFace.StencilFunc = D3D11_COMPARISON_ALWAYS;		// 总是通过测试
			dsDesc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;	// 用参考值替换模板值
		}
		else if (mode == Mode::Mask)
		{
			dsDesc.DepthEnable = FALSE;
			dsDesc.StencilEnable = TRUE;
			dsDesc.StencilReadMask = 0xFF;
			dsDesc.FrontFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;	// 不等于时通过
			dsDesc.FrontFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;		// 保持模板值不变
		}

		GetDevice()->CreateDepthStencilState(&dsDesc, &pStencil);
	}
	virtual void Bind() override
	{
		GetContext()->OMSetDepthStencilState(pStencil.Get(), 0xFF);
	}

	//static std::shared_ptr<Stencil> Resolve( Graphics& gfx,bool blending,std::optional<float> factor = {} );
	//static std::string GenerateUID( bool blending,std::optional<float> factor );
	//std::string GetUID() const noexcept override;
private:
	ComPtr<ID3D11DepthStencilState> pStencil;
};
