#include "ntxpch.h"
#include "RuntimeGlobalContext.h"
#include "Core/GameFramework/AudioManager.h"
#include "TickManager.h"
#include "Input/Mouse.h"
#include "Input/Keyboard.h"
#include "UI/DetailCustomManager.h"
#include "Core/GameFramework/Physics/PhysicsSystem.h"
void RuntimeGlobalContext::StartSystems()
{
	m_Mouse		= std::make_unique<Mouse>();
	m_Keyboard	= std::make_unique<Keyboard>();
	DetailCustomManager::Get().Init();

	m_TickManager = std::make_unique<TickManager>();
	m_AudioSystem = std::make_unique<AudioManager>();
	m_AudioSystem->Initialize();

	PhysicsSystem::Get().Initialize();
}

void RuntimeGlobalContext::ShutdownSystems()
{
	
	m_AudioSystem.reset();
	
	// 最后清理
	m_TickManager.reset();
}


