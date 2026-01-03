#pragma once
#include <Audio.h>
#include <unordered_map>
#include <string>
#include <memory>
#include "Tickable.h"

class AudioManager : public Tickable
{
public:
    AudioManager();
    ~AudioManager();
    virtual void Tick(float DeltaTime) override;
    bool Initialize();
    bool LoadAndPlay(const std::string& name, const std::wstring& filename, bool loop = false, float volume = 1.0f);
    bool Load(const std::string& name, const std::wstring& filename);
    void Play(const std::string& name, bool loop = false, float volume = 1.0f);
    void Stop(const std::string& name);
    void StopAll();
    void Pause(const std::string& name);
    void Resume(const std::string& name);
    void SetVolume(const std::string& name, float volume);
    void SetMasterVolume(float volume);
    void Update();

    bool IsPlaying(const std::string& name) const;

    static AudioManager& Get();
private:
    std::unique_ptr<DirectX::AudioEngine> AudioEngine;
    std::unordered_map<std::string, std::unique_ptr<DirectX::SoundEffect>> SoundEffects;
    std::unordered_map<std::string, std::unique_ptr<DirectX::SoundEffectInstance>> SoundInstances;

    void CleanupFinishedSounds();
};
