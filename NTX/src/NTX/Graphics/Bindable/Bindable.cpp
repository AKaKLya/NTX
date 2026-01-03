#include "ntxpch.h"
#include "Bindable.h"
#include "Core/GameFramework/RuntimeGlobalContext.h"


Bindable::Bindable()
{
}

Graphics* Bindable::GetGfx()
{
    return RuntimeGlobalContext::GetInstance().m_Gfx;
}

ID3D11Device* Bindable::GetDevice()
{
    return RuntimeGlobalContext::GetInstance().m_Gfx->pDevice.Get();
}

ID3D11DeviceContext* Bindable::GetContext()
{
    return RuntimeGlobalContext::GetInstance().m_Gfx->pContext.Get();
}


