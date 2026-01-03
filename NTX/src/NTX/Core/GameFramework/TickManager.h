#pragma once
#include <vector>
#include <functional>
#include <memory>
#include <unordered_set>


class Tickable;

class TickManager
{
public:
    TickManager() = default;
    ~TickManager() = default;

    void Tick(float deltaTime);

    void RegisterTickable(Tickable* tickable);
    void UnregisterTickable(Tickable* tickable);
    static TickManager& Get();

private:
    std::unordered_set<Tickable*> m_Tickables;
};
