#include "ntxpch.h"
#include "ComponentBase.h"
#include "Core/GameFramework/Actor.h"

GameScene* ComponentBase::GetScene()
{
    return m_Owner->GetScene();
}

DirectX::XMFLOAT3 ComponentBase::GetLocation()
{
    return m_Owner->GetLocation();
}

DirectX::XMFLOAT3 ComponentBase::GetRotation()
{
    return m_Owner->GetRotation();
}

DirectX::XMFLOAT3 ComponentBase::GetScale()
{
    return m_Owner->GetScale();
}
