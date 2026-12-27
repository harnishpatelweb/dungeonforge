#pragma once

#include "Config.h"

class AdventureState
{
public:
    AdventureState();

    void Reset();

    void EnterLevel(
        int level,
        int health,
        int gold
    );

    int GetLevel() const;
    int GetStartingHealth() const;
    int GetStartingGold() const;

    int CalculateTotalGold(
        int combatGold,
        int itemGold
    ) const;

private:
    int currentLevel;
    int startingHealth;
    int startingGold;
};
