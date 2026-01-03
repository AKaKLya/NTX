#pragma once
#include "ComponentBase.h"
class LightBaseComponent : public ComponentBase
{
public:
	FRIEND_BODY
	CLASS_BODY(LightBaseComponent, ComponentBase)

public:
	LightBaseComponent(AActor* owner);
	virtual ~LightBaseComponent();
	virtual void BeginPlay();
	virtual void Tick(float DeltaTime);
	virtual void BeginLight();
	virtual void EndLight();
};

