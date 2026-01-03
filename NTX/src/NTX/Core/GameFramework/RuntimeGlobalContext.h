#pragma once
#include <memory>
#include "Input/Keyboard.h"
#include "Input/Mouse.h"
#include "Core/GameFramework/TickManager.h"
#include "Core/GameFramework/AudioManager.h"


class Window;
class Camera;

class RuntimeGlobalContext
{
public:
	inline static RuntimeGlobalContext& GetInstance()
	{
		static RuntimeGlobalContext instance;
		return instance;
	}
	
	void StartSystems();
	void ShutdownSystems();
	float Time = 0.0f;
	float DeltaTime = 0.016f;
	std::unique_ptr<AudioManager> m_AudioSystem;
	std::unique_ptr<TickManager>  m_TickManager;
	std::unique_ptr<Mouse>		m_Mouse;
	std::unique_ptr<Keyboard>	m_Keyboard;
	Window* m_Window;

	Camera* m_camera = nullptr;
	class Graphics* m_Gfx = nullptr;
	class GameScene* m_CurrentScene = nullptr;

private:
	
	RuntimeGlobalContext() = default;
	~RuntimeGlobalContext() = default;

	RuntimeGlobalContext(const RuntimeGlobalContext&) = delete;
	RuntimeGlobalContext& operator=(const RuntimeGlobalContext&) = delete;
	RuntimeGlobalContext(RuntimeGlobalContext&&) = delete;
	RuntimeGlobalContext& operator=(RuntimeGlobalContext&&) = delete;

};


