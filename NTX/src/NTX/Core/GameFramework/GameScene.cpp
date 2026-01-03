#include "ntxpch.h"
#include "GameScene.h"
#include "Actor.h"
#include "Graphics/Camera.h"
#include "Core/GameFramework/RuntimeGlobalContext.h"

#include "Input/Mouse.h"
#include "Core/GameFramework/Component/StaticMeshComponent.h"
#include "Core/GameFramework/Component/PointLightComponent.h"
#include "Core/GameFramework/Component/BillboardComponent.h"
#include "Core/GameFramework/Physics/PhysicsSystem.h"

GameScene::GameScene()
{
    cam = SpawnActor<Camera>();
    RuntimeGlobalContext::GetInstance().m_camera = cam;
    cam->SetLocation({0.48f,6.05f,20.9f});
    cam->SetRotation({0.0f,0.21f,-3.06f});
}

GameScene::~GameScene()
{
	bShouldRender = false;
	m_Actors.clear();
}

void GameScene::Tick(float DeltaTime)
{
    Time += DeltaTime;
    if(bPhysicsSim)
    {
        PhysicsSystem::Get().Tick(DeltaTime);
        for (auto& actor : m_Actors)
        {
            actor->PhysicsTick(DeltaTime);
        }
    }
}

void GameScene::DestroyScene()
{
    Scene::DestroyScene();
    bShouldRender = false;
    m_Actors.clear();

	cam = SpawnActor<Camera>();
	RuntimeGlobalContext::GetInstance().m_camera = cam;
	cam->SetLocation({ 0.48f,6.05f,20.9f });
	cam->SetRotation({ 0.0f,0.21f,-3.06f });

    bShouldRender = true;
}

void GameScene::OnRender(float DeltaTime)
{
    if (bShouldRender == false) { return; }
   for (auto& actor : m_Actors)
   {
       actor->OnRenderer(DeltaTime);
   }
}

void GameScene::BeginLight()
{
    if (bShouldRender == false) { return; }
    for(auto Light : Lights)
	{
        if (Light)
        {
            Light->BeginLight();
        }
	}
}

void GameScene::EndLight()
{
    if (bShouldRender == false) { return; }
	for (auto Light : Lights)
	{
		if (Light)
		{
			Light->EndLight();
		}
	}
}

void GameScene::CreatePhysicsDemo()
{

}

void GameScene::AddBeginLight(LightBaseComponent* LighComponent)
{
    Lights.push_back(LighComponent);
}

void GameScene::AddEndLight(LightBaseComponent* LighComponent)
{
    Lights.push_back(LighComponent);
}

void GameScene::RemoveLight(LightBaseComponent* LighComponent)
{
    Lights.erase(std::remove_if(Lights.begin(), Lights.end(),
		[LighComponent](LightBaseComponent* RemoveLight)
	{
		return LighComponent == RemoveLight;
	}), Lights.end());
}
