#include "ProgressManager.h"
#include "Config.h"

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

namespace
{
    std::filesystem::path SavePath()
    {
        const char* home = std::getenv("HOME");

        if (home != nullptr && home[0] != '\0')
        {
            return std::filesystem::path(home) /
                   ".dungeonforge" /
                   "progress.dat";
        }

        return std::filesystem::path("save") /
               "progress.dat";
    }
}

ProgressManager::ProgressManager()
    : highestUnlocked(1),
      highestCompleted(0)
{
    Load();
}

bool ProgressManager::Load()
{
    std::ifstream file(SavePath());

    if (!file)
        return false;

    std::string header;

    int version = 0;
    int unlocked = 1;
    int completed = 0;

    if (!(file >> header
               >> version
               >> unlocked
               >> completed))
    {
        return false;
    }

    if (header != "DUNGEONFORGE" ||
        version != 1)
    {
        return false;
    }

    // Migrate a completed legacy three-level campaign.
    if (Config::TOTAL_LEVELS == 8 &&
        unlocked == 3 &&
        completed == 3)
    {
        unlocked = 3;
        completed = 2;
    }

    if (completed < 0 ||
        completed > Config::TOTAL_LEVELS ||
        unlocked < 1 ||
        unlocked > Config::TOTAL_LEVELS)
    {
        return false;
    }

    int expectedUnlocked = std::min(
        completed + 1,
        Config::TOTAL_LEVELS
    );

    if (unlocked != expectedUnlocked)
        return false;

    highestUnlocked = unlocked;
    highestCompleted = completed;

    return true;
}

bool ProgressManager::Save() const
{
    std::filesystem::path path = SavePath();

    std::error_code error;

    std::filesystem::create_directories(
        path.parent_path(),
        error
    );

    if (error)
        return false;

    std::filesystem::path temporary = path;
    temporary += ".tmp";

    std::ofstream file(
        temporary,
        std::ios::trunc
    );

    if (!file)
        return false;

    file << "DUNGEONFORGE 1\n";
    file << highestUnlocked << '\n';
    file << highestCompleted << '\n';

    file.close();

    if (!file)
        return false;

    std::filesystem::rename(
        temporary,
        path,
        error
    );

    return !error;
}

void ProgressManager::Reset()
{
    highestUnlocked = 1;
    highestCompleted = 0;
}

bool ProgressManager::CompleteLevel(int level)
{
    if (!IsUnlocked(level))
        return false;

    highestCompleted = std::max(
        highestCompleted,
        level
    );

    highestUnlocked = std::min(
        highestCompleted + 1,
        Config::TOTAL_LEVELS
    );

    return Save();
}

bool ProgressManager::IsUnlocked(int level) const
{
    return level >= 1 &&
           level <= highestUnlocked;
}

bool ProgressManager::IsCompleted(int level) const
{
    return level >= 1 &&
           level <= highestCompleted;
}

int ProgressManager::GetHighestUnlocked() const
{
    return highestUnlocked;
}

int ProgressManager::GetHighestCompleted() const
{
    return highestCompleted;
}
