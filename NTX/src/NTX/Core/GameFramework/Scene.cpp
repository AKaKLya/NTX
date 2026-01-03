#include "ntxpch.h"
#include "Scene.h"
#include "Graphics/Drawable/Drawable.h"


Scene::Scene()
{
	
}

Scene::~Scene()
{
	DestroyScene();
}

void Scene::DestroyScene()
{
	
}

void Scene::OnRender(float Dt)
{

	/*for (auto& b : drawables)
	{
		b->Update(Dt * 1);
		b->Draw(Gfx);
	}*/
}

