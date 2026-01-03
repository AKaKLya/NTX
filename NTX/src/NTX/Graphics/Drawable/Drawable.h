#pragma once
#include "../Graphics.h"
#include <DirectXMath.h>
#include <memory>
#include <vector>


class Bindable;

class Drawable
{
public:
    Drawable();
    virtual ~Drawable() = default;

    Drawable(const Drawable&) = delete;

    virtual DirectX::XMMATRIX GetTransformXM() const = 0;


    virtual void Draw() const;

protected:
    Graphics* Gfx;
    Bindable* AddBind(std::shared_ptr<Bindable> bind);

    const class IndexBuffer* pIndexBuffer = nullptr;
    std::vector<std::shared_ptr<Bindable>> binds;
};
