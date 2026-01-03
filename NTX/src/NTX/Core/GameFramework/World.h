#pragma once
#include "Object.h"
#include "entt.hpp"

class UWorld : public UObject
{
public:
	UWorld();
	virtual ~UWorld();

private:
	entt::registry m_Registry;
};

