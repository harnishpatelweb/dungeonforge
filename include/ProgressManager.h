#pragma once

class ProgressManager
{
public:
    ProgressManager();

    bool Load();
    bool Save() const;

    void Reset();

    bool CompleteLevel(int level);
    bool IsUnlocked(int level) const;
    bool IsCompleted(int level) const;

    int GetHighestUnlocked() const;
    int GetHighestCompleted() const;

private:
    int highestUnlocked;
    int highestCompleted;
};
