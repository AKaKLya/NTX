#pragma once

#include "Core/GameFramework/Object.h"

class Graphics;
class Scene : public UObject
{
public:
	Scene();
	virtual ~Scene();
	virtual void DestroyScene();
	virtual void BeginLight() {};
	virtual void OnRender(float DeltaTime);
	virtual void EndLight() {};

};


