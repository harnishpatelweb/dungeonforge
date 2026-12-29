#include "Preferences.h"

#include <chrono>
#include <cmath>
#include <fstream>
#include <iostream>

namespace
{
    int failures = 0;

    void Check(bool condition, const char* name)
    {
        std::cout
            << (condition ? "PASS: " : "FAIL: ")
            << name << '\n';

        if (!condition)
            ++failures;
    }

    bool Near(float a, float b)
    {
        return std::abs(a - b) < 0.001f;
    }
}

int main()
{
    auto stamp =
        std::chrono::steady_clock::now()
            .time_since_epoch().count();

    auto folder =
        std::filesystem::temp_directory_path() /
        ("dungeonforge-test-" +
         std::to_string(stamp));

    auto path = folder / "settings.dat";

    Preferences settings;

    Check(
        Near(settings.masterVolume, 0.85f),
        "Default master volume"
    );

    Check(
        Near(settings.musicVolume, 0.50f),
        "Default music volume"
    );

    Check(
        Near(settings.effectsVolume, 0.85f),
        "Default effects volume"
    );

    Check(
        !settings.Load(path),
        "Missing file handled safely"
    );

    settings.masterVolume = 0.65f;
    settings.musicVolume = 0.25f;
    settings.effectsVolume = 0.90f;

    settings.screenShake = false;
    settings.showFPS = true;
    settings.animatedBackground = false;
    settings.fullscreen = true;
    settings.mobileControls = true;

    Check(settings.Save(path),
        "Settings saved successfully");

    Preferences loaded;

    Check(loaded.Load(path),
        "Settings loaded successfully");

    Check(
        Near(loaded.masterVolume, 0.65f) &&
        Near(loaded.musicVolume, 0.25f) &&
        Near(loaded.effectsVolume, 0.90f),
        "Audio preferences preserved"
    );

    Check(
        !loaded.screenShake &&
        loaded.showFPS &&
        !loaded.animatedBackground,
        "Visual preferences preserved"
    );

    Check(
        loaded.fullscreen &&
        loaded.mobileControls,
        "Fullscreen and mobile preferences preserved"
    );

    {
        std::ofstream file(path);

        file << "DUNGEONFORGE_SETTINGS 1\n"
             << "2 -1 0.5 1 0 1\n";
    }

    Check(
        loaded.Load(path) &&
        Near(loaded.masterVolume, 1.0f) &&
        Near(loaded.musicVolume, 0.0f),
        "Out-of-range volumes clamped"
    );

    Preferences platformDefaults;

    Check(
        !loaded.fullscreen &&
        loaded.mobileControls ==
            platformDefaults.mobileControls,
        "Legacy settings migration"
    );

    {
        std::ofstream file(path);
        file << "INVALID DATA";
    }

    Check(
        !loaded.Load(path),
        "Invalid file rejected"
    );

    Check(
        Near(loaded.masterVolume, 1.0f),
        "Invalid file preserves existing settings"
    );

    Preferences defaults;

    Check(
        defaults.Save(path) &&
        loaded.Load(path) &&
        Near(loaded.masterVolume, 0.85f) &&
        loaded.screenShake,
        "Restore defaults persisted"
    );

    Check(
        loaded.fullscreen ==
            defaults.fullscreen &&
        loaded.mobileControls ==
            defaults.mobileControls,
        "Display and control defaults restored"
    );

    std::error_code error;
    std::filesystem::remove_all(folder, error);

    std::cout << "\n============================\n";

    if (failures == 0)
        std::cout << "ALL PREFERENCES VALIDATIONS PASSED\n";
    else
        std::cout << failures
                  << " VALIDATION FAILURES\n";

    return failures == 0 ? 0 : 1;
}
