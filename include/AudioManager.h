#pragma once

enum class MusicTrack
{
    NONE,
    MENU,
    DUNGEON,
    BOSS
};

enum class SoundEffect
{
    MENU,
    SWORD,
    HIT,
    HURT,
    ENEMY_DEFEAT,
    COIN,
    HEAL,
    CHEST,
    UNLOCK,
    PURCHASE,
    BOSS_IMPACT,
    VICTORY,
    DEFEAT,
    COUNT
};

namespace AudioManager
{
    void Initialize();
    void Shutdown();

    bool IsReady();

    void Update(float deltaTime);

    void SetMusic(MusicTrack track);
    void Play(SoundEffect effect);

    void SetMasterVolume(float volume);
    void SetMusicVolume(float volume);
    void SetEffectsVolume(float volume);

    float GetMasterVolume();
    float GetMusicVolume();
    float GetEffectsVolume();
}
