#pragma once
#include <string>

#include "Core/GameFramework/Object.h"
#include <DirectXMath.h>

#define FRIEND_BODY    friend class HierarchyManager;\
friend class HierachyRegister;\
friend class SceneSerializer;


/*
    static const char* GetStaticClassName()		{ return "Your Class Name"; }
    const char* _GetClassName() const override	{return "Your Class Name";}

*/

class AActor;
class ComponentBase : public UObject
{
public:
    FRIEND_BODY
    CLASS_BODY(ComponentBase, UObject)
    ComponentBase(AActor* Owner) :m_Owner(Owner) {}
    virtual ~ComponentBase() = default;

    virtual void BeginPlay() {}
    virtual void Tick(float DeltaTime) {}
    virtual void OnDestroy() {}
    virtual void OnRenderer(float DeltaTime) {};
    virtual void PhysicsTick(float DeltaTime) {};
    AActor* GetOwner() const { return m_Owner; }
    class GameScene* GetScene();

    DirectX::XMFLOAT3 GetLocation();
    DirectX::XMFLOAT3 GetRotation();
    DirectX::XMFLOAT3 GetScale();
protected:
    AActor* m_Owner;
};
