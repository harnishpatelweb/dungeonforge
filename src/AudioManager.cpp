#include "AudioManager.h"
#include "raylib.h"

#include <algorithm>
#include <array>

namespace
{
    constexpr int EFFECT_COUNT =
        static_cast<int>(SoundEffect::COUNT);

    std::array<Sound, EFFECT_COUNT> sounds{};
    std::array<bool, EFFECT_COUNT> soundLoaded{};

    std::array<Music, 3> music{};
    std::array<bool, 3> musicLoaded{};

    constexpr const char* SOUND_PATHS[] = {
        "assets/audio/sfx/menu.wav",
        "assets/audio/sfx/sword.wav",
        "assets/audio/sfx/hit.wav",
        "assets/audio/sfx/hurt.wav",
        "assets/audio/sfx/enemy_defeat.wav",
        "assets/audio/sfx/coin.wav",
        "assets/audio/sfx/heal.wav",
        "assets/audio/sfx/chest.wav",
        "assets/audio/sfx/unlock.wav",
        "assets/audio/sfx/purchase.wav",
        "assets/audio/sfx/boss_impact.wav",
        "assets/audio/sfx/victory.wav",
        "assets/audio/sfx/defeat.wav"
    };

    constexpr const char* MUSIC_PATHS[] = {
        "assets/audio/music/menu.wav",
        "assets/audio/music/dungeon.wav",
        "assets/audio/music/boss.wav"
    };

    bool ready = false;

    MusicTrack currentTrack = MusicTrack::NONE;

    float masterVolume = 0.85f;
    float musicVolume = 0.50f;
    float effectsVolume = 0.85f;

    float fadeVolume = 0.0f;

    int TrackIndex(MusicTrack track)
    {
        return static_cast<int>(track) - 1;
    }

    void ApplyVolumes()
    {
        if (!ready)
            return;

        ::SetMasterVolume(masterVolume);

        for (int i = 0; i < EFFECT_COUNT; ++i)
        {
            if (soundLoaded[i])
            {
                SetSoundVolume(
                    sounds[i],
                    effectsVolume
                );
            }
        }

        int index = TrackIndex(currentTrack);

        if (index >= 0 && index < 3 &&
            musicLoaded[index])
        {
            SetMusicVolume(
                music[index],
                musicVolume * fadeVolume
            );
        }
    }
}

namespace AudioManager
{
    void Initialize()
    {
        if (ready)
            return;

        InitAudioDevice();

        if (!IsAudioDeviceReady())
        {
            TraceLog(
                LOG_WARNING,
                "Audio unavailable. Continuing silently."
            );

            return;
        }

        ready = true;

        for (int i = 0; i < EFFECT_COUNT; ++i)
        {
            if (!FileExists(SOUND_PATHS[i]))
                continue;

            sounds[i] = LoadSound(SOUND_PATHS[i]);

            soundLoaded[i] =
                sounds[i].frameCount > 0;
        }

        for (int i = 0; i < 3; ++i)
        {
            if (!FileExists(MUSIC_PATHS[i]))
                continue;

            music[i] =
                LoadMusicStream(MUSIC_PATHS[i]);

            musicLoaded[i] =
                music[i].frameCount > 0;

            if (musicLoaded[i])
                music[i].looping = true;
        }

        ApplyVolumes();

        TraceLog(
            LOG_INFO,
            "DungeonForge audio initialized"
        );
    }

    bool IsReady()
    {
        return ready;
    }

    void Shutdown()
    {
        if (!ready)
            return;

        for (int i = 0; i < 3; ++i)
        {
            if (musicLoaded[i])
            {
                StopMusicStream(music[i]);
                UnloadMusicStream(music[i]);
                musicLoaded[i] = false;
            }
        }

        for (int i = 0; i < EFFECT_COUNT; ++i)
        {
            if (soundLoaded[i])
            {
                StopSound(sounds[i]);
                UnloadSound(sounds[i]);
                soundLoaded[i] = false;
            }
        }

        CloseAudioDevice();

        ready = false;
        currentTrack = MusicTrack::NONE;
    }

    void SetMusic(MusicTrack track)
    {
        if (!ready || track == currentTrack)
            return;

        int oldIndex = TrackIndex(currentTrack);

        if (oldIndex >= 0 && oldIndex < 3 &&
            musicLoaded[oldIndex])
        {
            StopMusicStream(music[oldIndex]);
        }

        currentTrack = track;
        fadeVolume = 0.0f;

        int index = TrackIndex(track);

        if (index >= 0 && index < 3 &&
            musicLoaded[index])
        {
            ::SetMusicVolume(music[index], 0.0f);
            PlayMusicStream(music[index]);
        }
    }

    void Update(float deltaTime)
    {
        if (!ready)
            return;

        int index = TrackIndex(currentTrack);

        if (index < 0 || index >= 3 ||
            !musicLoaded[index])
        {
            return;
        }

        fadeVolume = std::min(
            1.0f,
            fadeVolume +
                std::max(0.0f, deltaTime) * 0.8f
        );

        ::SetMusicVolume(
            music[index],
            musicVolume * fadeVolume
        );

        UpdateMusicStream(music[index]);
    }

    void Play(SoundEffect effect)
    {
        if (!ready)
            return;

        int index = static_cast<int>(effect);

        if (index < 0 ||
            index >= EFFECT_COUNT ||
            !soundLoaded[index])
        {
            return;
        }

        PlaySound(sounds[index]);
    }

    void SetMasterVolume(float volume)
    {
        masterVolume =
            std::clamp(volume, 0.0f, 1.0f);

        ApplyVolumes();
    }

    void SetMusicVolume(float volume)
    {
        musicVolume =
            std::clamp(volume, 0.0f, 1.0f);

        ApplyVolumes();
    }

    void SetEffectsVolume(float volume)
    {
        effectsVolume =
            std::clamp(volume, 0.0f, 1.0f);

        ApplyVolumes();
    }

    float GetMasterVolume()
    {
        return masterVolume;
    }

    float GetMusicVolume()
    {
        return musicVolume;
    }

    float GetEffectsVolume()
    {
        return effectsVolume;
    }
}
