#pragma once
#include "Core/GameFramework/Tickable.h"
#include <memory>
#include "Component/ComponentBase.h"
#include <unordered_set>
#include <DirectXMath.h>

#include "Object.h"


class SceneComponent;
class GameScene;

#define Actor_FRIEND_BODY friend class HierarchyManager; \
friend class HierachyRegister; \
friend class SceneSerializer;\
friend class GameScene;\
friend class SceneHierarchyPanel;

class AActor : public UObject
{
    Actor_FRIEND_BODY
    CLASS_BODY(AActor, UObject)
public:
    AActor();
    virtual ~AActor();

    virtual void BeginPlay();
    virtual void Tick(float DeltaTime) override;
    virtual void OnRenderer(float DeltaTime);
    void PhysicsTick(float DeltaTime);
    template<typename T,typename... Args>
    T* AddComponent(Args&&... args);

    template<typename T>
    T* GetComponent();

    template<typename T>
    std::vector<T*> GetComponents();

    std::vector<ComponentBase*> GetAllComponents();
    SceneComponent* GetRootComponent();

    void SetRootComponent(std::unique_ptr<SceneComponent> NewRootComponent);
    void RemoveComponent(ComponentBase* ToRemove);
    GameScene* GetScene() { return m_Scene; }
    //-------- Transform ---------//
    void SetLocation(DirectX::XMFLOAT3 Pos);
    void SetRotation(DirectX::XMFLOAT3 Rot);
    void SetScale(DirectX::XMFLOAT3 Sca);

    DirectX::XMFLOAT3 GetLocation() const;
    DirectX::XMFLOAT3 GetRotation() const;
    DirectX::XMFLOAT3 GetScale() const;

    DirectX::XMFLOAT3& GetLocationRef() ;
    DirectX::XMFLOAT3& GetRotationRef() ;
    DirectX::XMFLOAT3& GetScaleRef() ;

public:
	virtual std::string GetName() { return Name; }

    virtual bool ShouldSerialize() { return true; }
protected:
    std::string ClassName{ "AActor" };
    std::string Name{ "Actor" };

    //GameScene->SpawnActor时 自动初始化这个指针
    GameScene* m_Scene = nullptr;
    bool m_ShouldDestroy = false;

    std::vector<std::unique_ptr<ComponentBase>> Components;
    std::unique_ptr<SceneComponent> RootComponent;
};




template<typename T, typename... Args>
T* AActor::AddComponent(Args&&... args)
{
    static_assert(std::is_base_of<ComponentBase, T>::value, "T must be derived from ComponentBase");

    auto component = std::make_unique<T>(this,std::forward<Args>(args)...);
    component->BeginPlay();
    T* componentPtr = component.get();
    Components.push_back(std::move(component));

    return componentPtr;
}

template<typename T>
T* AActor::GetComponent()
{
    static_assert(std::is_base_of<ComponentBase, T>::value, "T must be derived from ComponentBase");

    for (auto& component : Components)
    {
        T* casted = Cast<T>(component.get());
        if (casted)
        {
            return casted;
        }
    }
    return nullptr;
}

template<typename T>
std::vector<T*> AActor::GetComponents()
{
    static_assert(std::is_base_of<ComponentBase, T>::value, "T must be derived from ComponentBase");

    std::vector<T*> foundComponents;
    for (auto& component : Components)
    {
        T* casted = Cast<T>(component.get());
        if (casted)
        {
            foundComponents.push_back(casted);
        }
    }
    return foundComponents;
}
