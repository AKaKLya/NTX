#pragma once
#include "PxPhysicsAPI.h"
#include <DirectXMath.h>

class StaticMeshComponent;
class PhysicsSystem
{
public:
	PhysicsSystem();
	~PhysicsSystem();

	static PhysicsSystem& Get();
	void Initialize();
	physx::PxRigidActor* AddActorDynamic(StaticMeshComponent* Component, DirectX::XMFLOAT3 Location, physx::PxMaterial* mat, physx::PxVec3 halfExtent = physx::PxVec3(1.0f));
	physx::PxRigidActor* AddActorStatic(StaticMeshComponent* Component,DirectX::XMFLOAT3 Location, physx::PxMaterial* mat, physx::PxVec3 halfExtent = physx::PxVec3(1.0f));
	void Tick(float DeltaTime);
	physx::PxMaterial* CreateMaterial(float staticFriction, float dynamicFriction, float restitution);

	StaticMeshComponent* RaycastFromScreen(DirectX::XMFLOAT2 screenPos, class Camera* camera,float screenWidth, float screenHeight);
	physx::PxRaycastBuffer Raycast(const DirectX::XMFLOAT3& origin,const DirectX::XMFLOAT3& direction,float maxDistance = 1000.0f);
private:
	physx::PxFoundation*			mFoundation;
	physx::PxPhysics*				mPhysics;
	physx::PxScene*					mScene;
	physx::PxDefaultCpuDispatcher*	mDispatcher;
	physx::PxDefaultAllocator		mAllocator;
	physx::PxDefaultErrorCallback	mErrorCallback;
};

