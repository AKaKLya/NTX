#pragma once
#include <memory>


class TickManager;

class Tickable
{
public:
    Tickable();
    virtual ~Tickable();
    virtual void Tick(float DeltaTime) = 0;

protected:
    void RegisterForTick();
    void UnregisterFromTick();

private:
    bool m_IsRegistered = false;
};
