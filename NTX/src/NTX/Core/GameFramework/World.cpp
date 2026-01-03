#include "ntxpch.h"
#include "World.h"

UWorld::UWorld()
{

	struct TransformComponent
	{
		float X = 0;
		TransformComponent() = default;
		TransformComponent(const TransformComponent&) = default;
		TransformComponent(float x) : X(x) {}


	};
	entt::entity entity = m_Registry.create();

}

UWorld::~UWorld()
{

}
