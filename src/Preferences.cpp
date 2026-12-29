#include "Preferences.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <string>

std::filesystem::path Preferences::DefaultPath()
{
    const char* home = std::getenv("HOME");

    if (!home)
        home = std::getenv("USERPROFILE");

    if (home && *home)
    {
        return std::filesystem::path(home) /
            ".dungeonforge" / "settings.dat";
    }

    return ".dungeonforge/settings.dat";
}

bool Preferences::Load(
    const std::filesystem::path& path)
{
    std::ifstream file(path);

    if (!file)
        return false;

    std::string magic;
    int version = 0;

    Preferences loaded;

    if (!(file >> magic >> version) ||
        magic != "DUNGEONFORGE_SETTINGS" ||
        (version != 1 && version != 2))
    {
        return false;
    }

    if (!(file
        >> loaded.masterVolume
        >> loaded.musicVolume
        >> loaded.effectsVolume
        >> loaded.screenShake
        >> loaded.showFPS
        >> loaded.animatedBackground))
    {
        return false;
    }

    if (version >= 2)
    {
        if (!(file
            >> loaded.fullscreen
            >> loaded.mobileControls))
        {
            return false;
        }
    }

    if (!std::isfinite(loaded.masterVolume) ||
        !std::isfinite(loaded.musicVolume) ||
        !std::isfinite(loaded.effectsVolume))
    {
        return false;
    }

    loaded.masterVolume = std::clamp(
        loaded.masterVolume, 0.0f, 1.0f
    );

    loaded.musicVolume = std::clamp(
        loaded.musicVolume, 0.0f, 1.0f
    );

    loaded.effectsVolume = std::clamp(
        loaded.effectsVolume, 0.0f, 1.0f
    );

    *this = loaded;

    return true;
}

bool Preferences::Save(
    const std::filesystem::path& path) const
{
    std::error_code error;

    if (!path.parent_path().empty())
    {
        std::filesystem::create_directories(
            path.parent_path(), error
        );

        if (error)
            return false;
    }

    auto temporary = path;
    temporary += ".tmp";

    std::ofstream file(temporary);

    if (!file)
        return false;

    file << "DUNGEONFORGE_SETTINGS 2\n"
         << masterVolume << '\n'
         << musicVolume << '\n'
         << effectsVolume << '\n'
         << screenShake << '\n'
         << showFPS << '\n'
         << animatedBackground << '\n'
         << fullscreen << '\n'
         << mobileControls << '\n';

    file.close();

    if (!file)
        return false;

    std::filesystem::rename(
        temporary, path, error
    );

    return !error;
}
