#pragma once
#include "Bindable.h"
#include "../Drawable/Drawable.h"
#include <DirectXMath.h>
#include "ConstantBuffers.h"


class TransformCbuf : public Bindable
{
    struct Transforms
    {
        DirectX::XMMATRIX modelView;
        DirectX::XMMATRIX modelViewProj;
        DirectX::XMMATRIX modelViewInvTrans;  // 新增：用于法线变换
    };

public:
    TransformCbuf(const Drawable& parent, UINT slot = 0);
    void Bind() override;

private:
    static std::unique_ptr<VertexConstantBuffer<Transforms>> pVcbuf;
    const Drawable& parent;
};
