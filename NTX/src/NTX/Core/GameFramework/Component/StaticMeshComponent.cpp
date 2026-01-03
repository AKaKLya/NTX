#include "ntxpch.h"
#include "StaticMeshComponent.h"
#include "Core/GameFramework/Actor.h"
#include "Core/GameFramework/Physics/PhysicsSystem.h"
#include "Core/GameFramework/GameScene.h"

StaticMeshComponent::StaticMeshComponent(AActor* owner, const std::string& modelPath, const std::string& texPath,
	const std::string& VS, const std::string& PS)
	: ComponentBase(owner),TexPath(texPath), VSPath(VS), PSPath(PS)
{
	LoadMesh(1.0f, modelPath, texPath, VS, PS);

	SetSimulation(false);
}

StaticMeshComponent::~StaticMeshComponent()
{
	if (m_RigidActor)
	{
		m_RigidActor->userData = nullptr; // 清除userData引用
		m_RigidActor->release();
		m_RigidActor = nullptr;
	}
}

void StaticMeshComponent::Tick(float DeltaTime)
{
	
}

void StaticMeshComponent::OnRenderer(float DeltaTime)
{
	if (m_Owner == nullptr)
	{
		return;
	}
	if (GetScene()->IsPhysicsSim() == false)
	{
		auto Pose = m_RigidActor->getGlobalPose();
		auto Location = GetLocation();
		Pose.p = physx::PxVec3(Location.x, Location.y, Location.z);
		m_RigidActor->setGlobalPose(Pose);
	}

	m_StaticMesh->SetPosition(m_Owner->GetLocation());
	m_StaticMesh->SetRotation(m_Owner->GetRotation());
	m_StaticMesh->SetScale(m_Owner->GetScale());
	m_StaticMesh->Draw();
}

void StaticMeshComponent::PhysicsTick(float DeltaTime)
{
	auto Transform = m_RigidActor->getGlobalPose();
	auto Position = Transform.p;
	m_Owner->SetLocation({ Position.x,Position.y,Position.z });
}

void StaticMeshComponent::OnCollision(StaticMeshComponent* Other)
{
	if (Other == nullptr)
	{
		return;
	}

	AActor* myActor = GetOwner();
	AActor* otherActor = Other->GetOwner();
	NTX_CORE_INFO("Actor:{} & {}",myActor->GetName(),otherActor->GetName());
}

void StaticMeshComponent::SetSimulation(bool sim)
{
	Simulation = sim;
	auto Location = GetLocation();
	m_PhysxMaterial = PhysicsSystem::Get().CreateMaterial(0.2,0.3,0.3);
	if (m_RigidActor)
	{
		m_RigidActor->release();
		m_RigidActor = nullptr;
	}

	if (Simulation == true)
	{
		physx::PxVec3 Half = physx::PxVec3(1.0f);
		
		m_RigidActor = PhysicsSystem::Get().AddActorDynamic(this,Location, m_PhysxMaterial,Half);
	}
	else
	{
		physx::PxVec3 Half = physx::PxVec3(1.0f);
		m_RigidActor = PhysicsSystem::Get().AddActorStatic(this,Location, m_PhysxMaterial,Half);
	}
}

void StaticMeshComponent::LoadMesh(const std::string& modelPath)
{
	LoadMesh(1.0f, modelPath, TexPath, VSPath, PSPath);
}

void StaticMeshComponent::LoadMesh(float scale, const std::string& modelPath, const std::string& texPath,
	const std::string& VSShader, const std::string& PSShader)
{
	TexPath = texPath;
	VSPath = VSShader;
	PSPath = PSShader;
	m_StaticMesh.release();
	DirectX::XMFLOAT3 MaterialColor = DirectX::XMFLOAT3(1.f, 1.f, 1.f);
	m_StaticMesh = std::make_unique<StaticMesh>(MaterialColor, scale, modelPath, texPath, VSShader, PSShader);
	ModelPath = modelPath;
}
