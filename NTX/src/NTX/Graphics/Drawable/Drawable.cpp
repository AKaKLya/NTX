#include "ntxpch.h"
#include "Drawable.h"
#include "../Bindable/Bindable.h"
#include "../Bindable/IndexBuffer.h"
#include "Core/GameFramework/RuntimeGlobalContext.h"

Drawable::Drawable()
{
    Gfx = RuntimeGlobalContext::GetInstance().m_Gfx;
}

void Drawable::Draw() const
{
    for (auto& b : binds)
    {
        b->Bind();
    }
    Gfx->DrawIndexed(pIndexBuffer->GetCount());
}

Bindable* Drawable::AddBind(std::shared_ptr<Bindable> bind)
{
    Bindable* ptr = bind.get();
	if (typeid(*bind) == typeid(IndexBuffer))
	{
		assert("Binding multiple index buffers not allowed" && pIndexBuffer == nullptr);
		pIndexBuffer = &static_cast<IndexBuffer&>(*bind);
	}
    binds.push_back(std::move(bind));
    return ptr;
}

