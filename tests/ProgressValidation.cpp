#include "ProgressManager.h"
#include "Config.h"

#include <algorithm>
#include <cstdlib>
#include <unistd.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

namespace
{
    int failures = 0;

    void Check(bool condition, const char* message)
    {
        std::cout
            << (condition ? "PASS: " : "FAIL: ")
            << message << '\n';

        if (!condition)
            ++failures;
    }
}

int main()
{
    std::string pattern =
        (fs::temp_directory_path() /
         "dungeonforge-progress-XXXXXX").string();

    char* directory = mkdtemp(pattern.data());

    if (!directory)
        return 1;

    fs::path root(directory);

    if (setenv("HOME", directory, 1) != 0)
    {
        fs::remove_all(root);
        return 1;
    }

    ProgressManager progress;

    Check(
        progress.GetHighestUnlocked() == 1,
        "Fresh campaign starts at Level 1"
    );

    Check(
        progress.GetHighestCompleted() == 0,
        "No completed chambers initially"
    );

    Check(
        !progress.IsUnlocked(2),
        "Level 2 initially locked"
    );

    Check(
        !progress.CompleteLevel(8),
        "Locked chamber completion rejected"
    );

    Check(
        !progress.CompleteLevel(0),
        "Invalid chamber rejected"
    );

    for (int level = 1;
         level <= Config::TOTAL_LEVELS;
         ++level)
    {
        std::cout << "\nTesting chamber "
                  << level << '\n';

        Check(
            progress.IsUnlocked(level),
            "Current chamber available"
        );

        Check(
            progress.CompleteLevel(level),
            "Chamber completion saved"
        );

        Check(
            progress.IsCompleted(level),
            "Completion recorded"
        );

        Check(
            progress.GetHighestUnlocked() ==
                std::min(
                    level + 1,
                    Config::TOTAL_LEVELS
                ),
            "Sequential unlocking"
        );

        ProgressManager reloaded;

        Check(
            reloaded.GetHighestCompleted() == level,
            "Progress survives reload"
        );
    }

    Check(
        progress.GetHighestCompleted() ==
            Config::TOTAL_LEVELS,
        "Full campaign completed"
    );

    Check(
        !progress.IsUnlocked(
            Config::TOTAL_LEVELS + 1
        ),
        "Out-of-range chamber rejected"
    );

    Check(
        progress.CompleteLevel(1) &&
        progress.GetHighestCompleted() ==
            Config::TOTAL_LEVELS,
        "Replaying chamber preserves progress"
    );

    progress.Reset();

    Check(
        progress.GetHighestUnlocked() == 1 &&
        progress.GetHighestCompleted() == 0,
        "New Adventure resets progression"
    );

    Check(
        progress.Save(),
        "Reset saved successfully"
    );

    ProgressManager resetReload;

    Check(
        resetReload.GetHighestUnlocked() == 1 &&
        resetReload.GetHighestCompleted() == 0,
        "Reset survives application restart"
    );

    fs::path save =
        root / ".dungeonforge" / "progress.dat";

    {
        std::ofstream file(save);
        file << "INVALID_SAVE\n";
    }

    Check(
        !resetReload.Load(),
        "Corrupted save rejected"
    );

    Check(
        resetReload.GetHighestUnlocked() == 1,
        "Invalid save preserves existing state"
    );

    {
        std::ofstream file(save);
        file << "DUNGEONFORGE 1\n8\n0\n";
    }

    Check(
        !resetReload.Load(),
        "Inconsistent progression rejected"
    );

    {
        std::ofstream file(save);
        file << "DUNGEONFORGE 1\n3\n3\n";
    }

    Check(
        resetReload.Load() &&
        resetReload.GetHighestUnlocked() == 3 &&
        resetReload.GetHighestCompleted() == 2,
        "Legacy campaign migration"
    );

    fs::remove_all(root);

    std::cout
        << "\n============================\n";

    if (failures == 0)
        std::cout
            << "ALL PROGRESSION VALIDATIONS PASSED\n";
    else
        std::cout << failures
                  << " VALIDATION FAILURES\n";

    return failures == 0 ? 0 : 1;
}
