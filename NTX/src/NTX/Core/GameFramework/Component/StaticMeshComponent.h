#pragma once
#include "ComponentBase.h"
#include "Graphics/Drawable/StaticMesh.h"
#include <memory>
#include "Graphics/Camera.h"
#include "PxPhysicsAPI.h"
class StaticMeshComponent : public ComponentBase
{
public:
	FRIEND_BODY
	CLASS_BODY(StaticMeshComponent, ComponentBase)
	StaticMeshComponent(AActor* owner,const std::string& modelPath = "assets\\models\\suzanne.obj",
		const std::string& texPath = "assets\\tex\\Ramp.png",
		const std::string& VS = "shaders/PhongVSBase.cso",const std::string& PS = "shaders/PhongPSBase.cso");

	virtual ~StaticMeshComponent();
	virtual void Tick(float DeltaTime) override ;
	virtual void OnRenderer(float DeltaTime) override;
	virtual void PhysicsTick(float DeltaTime) override;
	std::string GetModelPath()	const	{ return ModelPath; }
	std::string GetTexPath()	const	{ return TexPath; }
	std::string GetVSPath()	const	{ return VSPath; }
	std::string GetPSPath()	const	{ return PSPath; }

	void LoadMesh(const std::string& modelPath);
	void LoadMesh(float scale,const std::string& modelPath, const std::string& texPath, const std::string& VSShader, const std::string& PSShader);

	void OnCollision(StaticMeshComponent* Other);
	void SetSimulation(bool sim);
	bool GetSimulation() const { return Simulation; }
private:
	physx::PxMaterial* m_PhysxMaterial = nullptr;
	physx::PxRigidActor* m_RigidActor = nullptr;
	std::string ModelPath{"X"};
	std::string TexPath;
	std::string VSPath;
	std::string PSPath;
	std::unique_ptr<StaticMesh> m_StaticMesh;
	bool Simulation = false;
};

