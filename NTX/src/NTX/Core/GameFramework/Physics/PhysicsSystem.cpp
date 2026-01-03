#include "ntxpch.h"
#include "PhysicsSystem.h"
#include "PxPhysicsAPI.h"
#include "Core/GameFramework/Component/StaticMeshComponent.h"
#include "Core/GameFramework/RuntimeGlobalContext.h"
class ContactReportCallback : public physx::PxSimulationEventCallback
{
	void onConstraintBreak(physx::PxConstraintInfo* /*constraints*/, physx::PxU32 /*count*/)	PX_OVERRIDE
	{
		using namespace physx;
		printf("onConstraintBreak\n");
	}

	void onWake(physx::PxActor** /*actors*/, physx::PxU32 /*count*/)	PX_OVERRIDE
	{
		using namespace physx;
		printf("onWake\n");
	}

	void onSleep(physx::PxActor** /*actors*/, physx::PxU32 /*count*/)	PX_OVERRIDE
	{
		using namespace physx;
		printf("onSleep\n");
	}

	void onTrigger(physx::PxTriggerPair* pairs, physx::PxU32 count)	PX_OVERRIDE
	{
		using namespace physx;
		//		printf("onTrigger: %d trigger pairs\n", count);
		while (count--)
		{
			const physx::PxTriggerPair& current = *pairs++;
			if (current.status & PxPairFlag::eNOTIFY_TOUCH_FOUND)
				printf("Shape is entering trigger volume\n");
			if (current.status & PxPairFlag::eNOTIFY_TOUCH_LOST)
				printf("Shape is leaving trigger volume\n");
		}
	}

	void onAdvance(const physx::PxRigidBody* const*, const physx::PxTransform*, const physx::PxU32)	PX_OVERRIDE
	{
		using namespace physx;
		printf("onAdvance\n");
	}

	void onContact(const physx::PxContactPairHeader& pairHeader, const physx::PxContactPair* pairs, physx::PxU32 count)	PX_OVERRIDE
	{
		using namespace physx;

		// 检查是否有两个有效的actor
		if (!pairHeader.actors[0] || !pairHeader.actors[1])
		{
			return;
		}

		// 获取userData（StaticMeshComponent指针）
		StaticMeshComponent* component0 = static_cast<StaticMeshComponent*>(pairHeader.actors[0]->userData);
		StaticMeshComponent* component1 = static_cast<StaticMeshComponent*>(pairHeader.actors[1]->userData);

		// 确保两个组件都存在
		if (!component0 || !component1)
		{
			return;
		}

		// 检查碰撞事件类型
		bool contactFound = false;
		bool contactLost = false;

		// 遍历所有接触对
		for (PxU32 i = 0; i < count; ++i)
		{
			const PxContactPair& current = pairs[i];

			if (current.events & (PxPairFlag::eNOTIFY_TOUCH_FOUND | PxPairFlag::eNOTIFY_TOUCH_CCD))
			{
				contactFound = true;
			}
			if (current.events & PxPairFlag::eNOTIFY_TOUCH_LOST)
			{
				contactLost = true;
			}
		}

		// 处理碰撞开始
		if (contactFound)
		{
			component0->OnCollision(component1);
			component1->OnCollision(component0);
		}

		// 处理碰撞结束
		if (contactLost)
		{
			printf("Collision ended between components %p and %p\n", component0, component1);
			// Call OnCollisionEnd
		}
	}
};

static physx::PxFilterFlags triggersUsingFilterCallback(physx::PxFilterObjectAttributes /*attributes0*/, physx::PxFilterData /*filterData0*/,
	physx::PxFilterObjectAttributes /*attributes1*/, physx::PxFilterData /*filterData1*/,
	physx::PxPairFlags& pairFlags, const void* /*constantBlock*/, physx::PxU32 /*constantBlockSize*/)
{
	// 默认允许所有碰撞
	pairFlags = physx::PxPairFlag::eCONTACT_DEFAULT;

	// 添加接触通知标志 - 这是关键！
	pairFlags |= physx::PxPairFlag::eNOTIFY_TOUCH_FOUND;    // 碰撞开始
	pairFlags |= physx::PxPairFlag::eNOTIFY_TOUCH_LOST;     // 碰撞结束
	pairFlags |= physx::PxPairFlag::eNOTIFY_TOUCH_PERSISTS; // 持续碰撞

	// 如果需要CCD
	pairFlags |= physx::PxPairFlag::eDETECT_CCD_CONTACT;
	pairFlags |= physx::PxPairFlag::eNOTIFY_TOUCH_CCD;

	// 添加接触点信息（可选）
	pairFlags |= physx::PxPairFlag::eNOTIFY_CONTACT_POINTS;

	return physx::PxFilterFlag::eCALLBACK;
}

class TriggersFilterCallback : public physx::PxSimulationFilterCallback
{
	virtual	physx::PxFilterFlags pairFound(physx::PxU64 /*pairID*/,
		physx::PxFilterObjectAttributes /*attributes0*/, physx::PxFilterData /*filterData0*/, const physx::PxActor* /*a0*/, const physx::PxShape* s0,
		physx::PxFilterObjectAttributes /*attributes1*/, physx::PxFilterData /*filterData1*/, const physx::PxActor* /*a1*/, const physx::PxShape* s1,
		physx::PxPairFlags& pairFlags)	PX_OVERRIDE
	{
		using namespace physx;


		// 检查是否为触发器
		bool isTrigger0 = s0->getFlags() & PxShapeFlag::eTRIGGER_SHAPE;
		bool isTrigger1 = s1->getFlags() & PxShapeFlag::eTRIGGER_SHAPE;

		if (isTrigger0 || isTrigger1)
		{
			// 触发器对
			pairFlags = PxPairFlag::eTRIGGER_DEFAULT;
		}
		else
		{
			// 普通碰撞对 - 启用所有通知
			pairFlags = PxPairFlag::eSOLVE_CONTACT;
			pairFlags |= PxPairFlag::eDETECT_DISCRETE_CONTACT;
			pairFlags |= PxPairFlag::eDETECT_CCD_CONTACT;
			pairFlags |= PxPairFlag::eNOTIFY_TOUCH_FOUND;
			pairFlags |= PxPairFlag::eNOTIFY_TOUCH_LOST;
			pairFlags |= PxPairFlag::eNOTIFY_TOUCH_PERSISTS;
			pairFlags |= PxPairFlag::eNOTIFY_CONTACT_POINTS;
			pairFlags |= PxPairFlag::eNOTIFY_TOUCH_CCD;
		}

		return PxFilterFlags();
	}

	virtual	void pairLost(physx::PxU64 /*pairID*/,
		physx::PxFilterObjectAttributes /*attributes0*/, physx::PxFilterData /*filterData0*/,
		physx::PxFilterObjectAttributes /*attributes1*/, physx::PxFilterData /*filterData1*/,
		bool /*objectRemoved*/)	PX_OVERRIDE
	{
		using namespace physx;
		//		printf("pairLost\n");
	}

	virtual	bool statusChange(physx::PxU64& /*pairID*/, physx::PxPairFlags& /*pairFlags*/, physx::PxFilterFlags& /*filterFlags*/)	PX_OVERRIDE
	{
		using namespace physx;
		//		printf("statusChange\n");
		return false;
	}
};
static TriggersFilterCallback gTriggersFilterCallback;
static ContactReportCallback gContactReportCallback;

PhysicsSystem::PhysicsSystem()
{
}

PhysicsSystem::~PhysicsSystem()
{

}

PhysicsSystem& PhysicsSystem::Get()
{
	static PhysicsSystem instance;
	return instance;
}

static physx::PxMaterial* gMaterial = NULL;

void PhysicsSystem::Initialize()
{
	using namespace physx;
	mFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, mAllocator, mErrorCallback);
	mPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *mFoundation,PxTolerancesScale());
	const PxU32 numCores = PxThread::getNbPhysicalCores();
	mDispatcher = PxDefaultCpuDispatcherCreate(numCores == 0 ? 0 : numCores - 1);

	physx::PxSceneDesc SceneDesc(mPhysics->getTolerancesScale());
	SceneDesc.cpuDispatcher = mDispatcher;
	SceneDesc.gravity = PxVec3(0, -9.81f, 0);
	SceneDesc.simulationEventCallback = &gContactReportCallback;
	SceneDesc.filterShader = triggersUsingFilterCallback;
	SceneDesc.filterCallback = &gTriggersFilterCallback;
	SceneDesc.flags |= PxSceneFlag::eENABLE_CCD;
	SceneDesc.flags |= PxSceneFlag::eENABLE_PCM;
	SceneDesc.flags |= PxSceneFlag::eENABLE_STABILIZATION;

	mScene = mPhysics->createScene(SceneDesc);
	
	gMaterial = mPhysics->createMaterial(1.0f, 1.0f, 0.0f);
	PxRigidStatic* groundPlane = PxCreatePlane(*mPhysics, PxPlane(0, 1, 0, 0), *gMaterial);
	mScene->addActor(*groundPlane);
}

physx::PxRigidActor* PhysicsSystem::AddActorDynamic(StaticMeshComponent* Component, DirectX::XMFLOAT3 Location, physx::PxMaterial* mat, physx::PxVec3 halfExtent)
{
	/*
	  triggersUsingFilterCallback -> TriggersFilterCallback::pairFound -> ContactReportCallback::onContact
	  ->StaticMeshComponent::OnCollision
	*/

	using namespace physx;
	PxShape* shape = mPhysics->createShape(PxBoxGeometry(halfExtent), *mat);

	shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
	shape->setFlag(PxShapeFlag::eSCENE_QUERY_SHAPE, true);
	shape->setFlag(PxShapeFlag::eVISUALIZATION, true);

	PxFilterData filterData;
	filterData.word0 = 1; // 碰撞组
	filterData.word1 = 1; // 碰撞掩码
	shape->setSimulationFilterData(filterData);
	shape->setQueryFilterData(filterData);

	physx::PxRigidBody* body = mPhysics->createRigidDynamic(PxTransform(Location.x, Location.y, Location.z));
	body->userData = Component;

	body->attachShape(*shape);

	PxRigidBodyExt::updateMassAndInertia(*body, 1.0f);
	mScene->addActor(*body);
	shape->release();

	body->setRigidBodyFlag(PxRigidBodyFlag::eENABLE_CCD, true);
	
	return body;
}

physx::PxRigidActor* PhysicsSystem::AddActorStatic(StaticMeshComponent* Component, DirectX::XMFLOAT3 Location, physx::PxMaterial* mat, physx::PxVec3 halfExtent)
{
	using namespace physx;

	PxShape* shape = mPhysics->createShape(PxBoxGeometry(halfExtent), *mat);

	// 设置形状标志以启用接触通知
	shape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, true);
	shape->setFlag(PxShapeFlag::eSCENE_QUERY_SHAPE, true);
	shape->setFlag(PxShapeFlag::eVISUALIZATION, true);

	// 设置形状的filter data以启用碰撞通知
	PxFilterData filterData;
	filterData.word0 = 1; // 碰撞组
	filterData.word1 = 1; // 碰撞掩码
	shape->setSimulationFilterData(filterData);
	shape->setQueryFilterData(filterData);

	auto body = mPhysics->createRigidStatic(PxTransform(Location.x, Location.y, Location.z));
	body->userData = Component;

	body->attachShape(*shape);
	mScene->addActor(*body);
	shape->release();
	return body;
}

void PhysicsSystem::Tick(float DeltaTime)
{
	mScene->simulate(DeltaTime);
	mScene->fetchResults(true);
}

physx::PxMaterial* PhysicsSystem::CreateMaterial(float staticFriction, float dynamicFriction, float restitution)
{
	return mPhysics->createMaterial(staticFriction, dynamicFriction, restitution);;
}


physx::PxRaycastBuffer PhysicsSystem::Raycast(const DirectX::XMFLOAT3& origin, const DirectX::XMFLOAT3& direction, float maxDistance)
{
	using namespace physx;

	PxRaycastBuffer hit;
	PxQueryFilterData filterData(PxQueryFlag::eSTATIC | PxQueryFlag::eDYNAMIC);
	filterData.flags |= PxQueryFlag::ePREFILTER;

	auto Origin = PxVec3(origin.x, origin.y, origin.z);
	auto Dir = PxVec3(direction.x, direction.y, direction.z).getNormalized();
	mScene->raycast(Origin,Dir,maxDistance, hit,PxHitFlag::eDEFAULT, filterData);

	return hit;
}

StaticMeshComponent* PhysicsSystem::RaycastFromScreen(DirectX::XMFLOAT2 screenPos, Camera* camera, float screenWidth, float screenHeight)
{
	using namespace DirectX;

	if (!camera || !mScene)
	{
		return nullptr;
	}
	/*	3D -> 2D:										2D -> 3D:
	*	世界坐标 (World Space)							屏幕坐标 (Screen Space)
	*		↓ 乘以视图矩阵 (View Matrix)						↓ 视口逆变换
	*	相机坐标 (Camera/View Space)						标准化设备坐标 (NDC)
	*		↓ 乘以投影矩阵 (Projection Matrix)				↓ 逆投影变换
	*	裁剪坐标 (Clip Space)								相机坐标 (Camera/View Space)
	*		↓ 透视除法 (除以w分量)								↓ 逆视图变换
	*	标准化设备坐标 (NDC)								世界坐标 (World Space)
	*		↓ 视口变换 (Viewport Transform)
	*	屏幕坐标 (Screen Space)
	*/

	/*	1. 将屏幕坐标转换为标准化设备坐标 (NDC: -1到1)
	*	任何从区间 [a, b] 到 [c, d] 的线性变换都可以表示为：y = c + (d-c) * (x-a)/(b-a)
	*	屏幕X坐标：x_screen ∈ [0, screenWidth-1] -> x_ndc ∈ [-1, 1]
	*	x_ndc = -1 + (1 - (-1)) * (x_screen - 0) / (screenWidth - 0)
	*		  = -1 + 2 * x_screen / screenWidth
	*		  = (2.0f * screenPos.x) / screenWidth - 1.0f;
	*/
	float ndcX = (2.0f * screenPos.x) / screenWidth - 1.0f;
	float ndcY = 1.0f - (2.0f * screenPos.y) / screenHeight; // Y轴反转


	/*	2. 获取相机矩阵
	*	View Matrix			- 将世界坐标系中的点转换到相机坐标系
	*	Projection Matrix	- 将相机坐标系中的点转换到裁剪空间
	*/
	XMMATRIX viewMatrix = camera->GetMatrix();
	XMMATRIX projectionMatrix = RuntimeGlobalContext::GetInstance().m_Gfx->GetProjection();

	/*	3. 计算逆投影矩阵
	*	正向渲染管道：世界空间 → 相机空间 → 裁剪空间 → NDC → 屏幕空间
	*	逆向管道：	屏幕空间 → NDC → 裁剪空间 → 相机空间 → 世界空间
	* 
	*	从NDC到裁剪空间需要逆投影变换：clip_point = projection_matrix × camera_point
	*	camera_point = inv(projection_matrix) × clip_point
	*/
	XMVECTOR det;
	XMMATRIX invProjection = XMMatrixInverse(&det, projectionMatrix);

	// 检查逆矩阵是否有效
	float determinant = XMVectorGetX(det);
	if (fabs(determinant) < 1e-6f)
	{
		return nullptr;
	}

	/*	4. NDC坐标到相机空间的转换
	*	齐次坐标 - 3D点:(x, y, z, 1) - 3D向量:(x, y, z, 0)
	*	起点（相机空间原点）	:	(0, 0, 0, 1)
	*	终点（远裁剪面上的点）	:	(ndcX, ndcY, 1, 1)
	*	NDC坐标的Z=1对应远裁剪面,确保射线穿过整个视锥体
	*
	*	rayEndCamera = invProjection × (ndcX, ndcY, 1, 1)
	*	XMVector3TransformCoord : 通过给定矩阵转换 3D 向量，将结果投影回 w = 1。
	*
	*	逆透视除法：恢复被投影变换"压缩"的深度信息
	*	逆非线性映射：将NDC的线性深度[0,1]映射回相机空间的实际深度值
	*/
	XMVECTOR rayOriginCamera = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);
	XMVECTOR rayEndCamera = XMVectorSet(ndcX, ndcY, 1.0f, 1.0f);
	rayEndCamera = XMVector3TransformCoord(rayEndCamera, invProjection);


	/*	5. 相机空间到世界空间的转换
	*	逆视图变换 - 视图矩阵 V 将世界坐标转换到相机坐标：camera_point = V × world_point
	*	逆视图变换 V逆 将相机坐标转换回世界坐标：world_point = V逆 × camera_point
	*	
	*	射线的世界空间表示:
	*	rayOriginWorld：相机在世界空间中的位置
	*	rayEndWorld：远裁剪面上对应点的世界坐标
	*	这两个点定义了一条从相机出发，穿过屏幕指定点，一直延伸到远裁剪面的射线。
	*/
	XMMATRIX invView = XMMatrixInverse(nullptr, viewMatrix);
	XMVECTOR rayOriginWorld = XMVector3TransformCoord(rayOriginCamera, invView);
	XMVECTOR rayEndWorld = XMVector3TransformCoord(rayEndCamera, invView);

	// 6. 计算射线方向
	XMVECTOR rayDir = XMVectorSubtract(rayEndWorld, rayOriginWorld);
	rayDir = XMVector3Normalize(rayDir);

	// 7. 提取坐标值
	XMFLOAT3 originWorld, directionWorld;
	XMStoreFloat3(&originWorld, rayOriginWorld);
	XMStoreFloat3(&directionWorld, rayDir);

	physx::PxRaycastBuffer hit = Raycast(originWorld, directionWorld, 1000.0f);
	if (hit.hasBlock)
	{
		physx::PxVec3 HitPosition = hit.block.position;

		physx::PxRigidActor* hitActor = hit.block.actor;
		if (hitActor && hitActor->userData)
		{
			return static_cast<StaticMeshComponent*>(hitActor->userData);
		}
	}

	return nullptr;
}