#pragma once

namespace LevelSelector
{
    void Reset();

    bool IsOpen();

    int Update(
        int currentLevel,
        int highestUnlocked = 1,
        int highestCompleted = 0
    );

    void Draw(
        int currentLevel,
        int highestUnlocked = 1,
        int highestCompleted = 0
    );
}
