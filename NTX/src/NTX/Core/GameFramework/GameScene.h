#pragma once
#include <unordered_set>
#include "Scene.h"
#include "Tickable.h"
#include <functional>
#include <vector>
#include <Jolt/Physics/Body/Body.h>

class AActor;
class LightBaseComponent;
class GameScene : public Scene
{
	friend class SceneHierarchyPanel;
	friend class SceneSerializer;
	friend class ImguiManager;
public:
	GameScene();
	~GameScene();
	virtual void Tick(float DeltaTime) override;
	virtual void DestroyScene() override;
	virtual void OnRender(float DeltaTime) override;
	virtual void BeginLight() override;
	virtual void EndLight() override;
	std::string Name = "GameScene";
	void CreatePhysicsDemo();
	void AddBeginLight(LightBaseComponent* LighComponent);
	void AddEndLight(LightBaseComponent* LighComponent);
	void RemoveLight(LightBaseComponent* LighComponent);

	bool IsPhysicsSim() { return bPhysicsSim; }
public:
	class Camera* cam;
	template<class T, typename... Args>
	T* SpawnActor(Args&&... args);

	template<class T>
	T* GetActorOfClass();

	template<class T>
	std::vector<T*> GetAllActorsOfClass();

private:
	bool bShouldRender = true;
	bool bPhysicsSim = false;
	std::vector<LightBaseComponent*> Lights;

	std::vector<std::unique_ptr<class AActor>> m_Actors;
	float Time = 0.0f;

	AActor* m_SelectedActor;

};


template<class T, typename... Args>
inline T* GameScene::SpawnActor(Args&&... args)
{
	static_assert(std::is_base_of<AActor, T>::value, "T must be derived from Actor");

	auto actor = std::make_unique<T>(std::forward<Args>(args)...);
	actor->m_Scene = this;
	actor->BeginPlay();
	T* actorPtr = actor.get();
	m_Actors.push_back(std::move(actor));
	return actorPtr;
}


template<class T>
inline T* GameScene::GetActorOfClass()
{
	for (auto& actor : m_Actors)
	{
		T* TheActor = Cast<T*>(actor.get());
		if (TheActor != nullptr && TheActor->ShouldDestroy() == false)
		{
			return TheActor;
		}
	}
	return nullptr;
}

template<class T>
inline std::vector<T*> GameScene::GetAllActorsOfClass()
{
	static_assert(std::is_base_of<AActor, T>::value, "T must be derived from Actor");

	std::vector<T*> FindActors;
	FindActors.reserve(m_Actors.size() / 2);
	for (auto& actor : m_Actors)
	{
		T* TheActor = Cast<T*>(actor.get());
		if (TheActor != nullptr && TheActor->ShouldDestroy() == false)
		{
			FindActors.push_back(TheActor);
		}
	}
	return FindActors;
}
