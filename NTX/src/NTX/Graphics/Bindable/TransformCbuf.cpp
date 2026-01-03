#include "ntxpch.h"
#include "TransformCbuf.h"


TransformCbuf::TransformCbuf(const Drawable& parent, UINT slot) :
    parent(parent)
{
    if (!pVcbuf)
    {
        pVcbuf = std::make_unique<VertexConstantBuffer<Transforms>>(slot);
    }
}

void TransformCbuf::Bind()
{
    const auto model = parent.GetTransformXM();      // 世界变换
    const auto view = GetGfx()->GetCamera();         // 视图矩阵
    const auto proj = GetGfx()->GetProjection();     // 投影矩阵

    const auto modelView = model * view;
    const auto modelViewProj = model * view * proj;

    // 世界空间法线变换矩阵
    auto modelInvTrans = XMMatrixInverse(nullptr, model);
    modelInvTrans = XMMatrixTranspose(modelInvTrans);

    const Transforms tf =
    {
        XMMatrixTranspose(model),           // 改为世界矩阵
        XMMatrixTranspose(modelViewProj),
        XMMatrixTranspose(modelInvTrans)    // 世界空间法线变换
    };
    pVcbuf->Update(tf);
    pVcbuf->Bind();
}

std::unique_ptr<VertexConstantBuffer<TransformCbuf::Transforms>> TransformCbuf::pVcbuf;
