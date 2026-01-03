#include "ntxpch.h"
#include "Tickable.h"
#include "RuntimeGlobalContext.h"
#include "TickManager.h"


Tickable::Tickable()
{
    RegisterForTick();
}

Tickable::~Tickable()
{
    UnregisterFromTick();
}

void Tickable::RegisterForTick()
{
    if (!m_IsRegistered)
    {
        auto tickManager = RuntimeGlobalContext::GetInstance().m_TickManager.get();
        if (tickManager)
        {
            tickManager->RegisterTickable(this);
            m_IsRegistered = true;
        }
    }
}

void Tickable::UnregisterFromTick()
{
    if (m_IsRegistered)
    {
        auto tickManager = RuntimeGlobalContext::GetInstance().m_TickManager.get();
        if (tickManager)
        {
            tickManager->UnregisterTickable(this);
            m_IsRegistered = false;
        }
    }
}
