#pragma once

#include <filesystem>

struct Preferences
{
    float masterVolume = 0.85f;
    float musicVolume = 0.50f;
    float effectsVolume = 0.85f;

    bool screenShake = true;
    bool showFPS = false;
    bool animatedBackground = true;

    static std::filesystem::path DefaultPath();

    bool Load(const std::filesystem::path& path);
    bool Save(const std::filesystem::path& path) const;
};
