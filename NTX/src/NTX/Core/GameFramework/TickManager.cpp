#include "ntxpch.h"
#include "TickManager.h"
#include "RuntimeGlobalContext.h"
#include "Tickable.h"
#include <algorithm>


void TickManager::Tick(float deltaTime)
{
    for (auto tickable : m_Tickables)
    {
        if (tickable)
        {
            tickable->Tick(deltaTime);
        }
    }
}

void TickManager::RegisterTickable(Tickable* tickable)
{
    if (tickable)
    {
        m_Tickables.insert(tickable);
    }
}

void TickManager::UnregisterTickable(Tickable* tickable)
{
    if (tickable)
    {
        m_Tickables.erase(tickable);
    }
}

TickManager &TickManager::Get()
{
    return *RuntimeGlobalContext::GetInstance().m_TickManager.get();
}
