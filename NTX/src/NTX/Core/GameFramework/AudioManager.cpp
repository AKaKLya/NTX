#include "ntxpch.h"
#include "AudioManager.h"
#include "RuntimeGlobalContext.h"


AudioManager::AudioManager()
{
   
}

AudioManager::~AudioManager()
{
    StopAll();
    if (AudioEngine)
    {
        AudioEngine->Suspend();
    }
}

void AudioManager::Tick(float DeltaTime)
{
    Update();
}

bool AudioManager::Initialize()
{
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    AudioEngine = std::make_unique<DirectX::AudioEngine>();
    if (AudioEngine == nullptr)
    {
        return false;
    }
    NTX_CORE_INFO("AudioManager Init.");
    return true;
}

bool AudioManager::LoadAndPlay(const std::string& name, const std::wstring& filename, bool loop, float volume)
{
    bool LoadState = Load(name,filename);
    if (LoadState = false)
    {
        return false;
    }
    Play(name,loop,volume);
    return true;
}

bool AudioManager::Load(const std::string& name, const std::wstring& filename)
{
    if (AudioEngine == nullptr)
    {
        return false;
    }

   auto soundEffect = std::make_unique<DirectX::SoundEffect>(AudioEngine.get(), filename.c_str());
   SoundEffects[name] = std::move(soundEffect);
   return true;
}

void AudioManager::Play(const std::string& name, bool loop, float volume)
{
    auto it = SoundEffects.find(name);
    if (it != SoundEffects.end() && AudioEngine)
    {
        // 停止同名的已有实例
        Stop(name);

        auto instance = it->second->CreateInstance();
        instance->SetVolume(volume);
        instance->Play(loop);

        SoundInstances[name] = std::move(instance);
    }
}

void AudioManager::Stop(const std::string& name)
{
    auto it = SoundInstances.find(name);
    if (it != SoundInstances.end())
    {
        it->second->Stop();
        SoundInstances.erase(it);
    }
}

void AudioManager::StopAll()
{
    for (auto& instance : SoundInstances)
    {
        instance.second->Stop();
    }
    SoundInstances.clear();
}

void AudioManager::Pause(const std::string& name)
{
    auto it = SoundInstances.find(name);
    if (it != SoundInstances.end())
    {
        it->second->Pause();
    }
}

void AudioManager::Resume(const std::string& name)
{
    auto it = SoundInstances.find(name);
    if (it != SoundInstances.end())
    {
        it->second->Resume();
    }
}

void AudioManager::SetVolume(const std::string& name, float volume)
{
    auto it = SoundInstances.find(name);
    if (it != SoundInstances.end())
    {
        it->second->SetVolume(volume);
    }
}

void AudioManager::SetMasterVolume(float volume)
{
    if (AudioEngine)
    {
        AudioEngine->SetMasterVolume(volume);
    }
}

void AudioManager::Update()
{
    if (AudioEngine && !AudioEngine->Update())
    {
        if (AudioEngine->IsCriticalError())
        {
            // 音频设备丢失，可以在这里处理
        }
    }
    CleanupFinishedSounds();
}

bool AudioManager::IsPlaying(const std::string& name) const
{
    auto it = SoundInstances.find(name);
    return it != SoundInstances.end() &&
        it->second->GetState() == DirectX::SoundState::PLAYING;
}



void AudioManager::CleanupFinishedSounds()
{
    auto it = SoundInstances.begin();
    while (it != SoundInstances.end())
    {
        if (it->second->GetState() == DirectX::SoundState::STOPPED)
        {
            it = SoundInstances.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

AudioManager& AudioManager::Get()
{
    return *RuntimeGlobalContext::GetInstance().m_AudioSystem.get();
}
