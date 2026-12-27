#include "AdventureState.h"

#include <algorithm>

AdventureState::AdventureState()
{
    Reset();
}

void AdventureState::Reset()
{
    currentLevel = 1;
    startingHealth = Config::PLAYER_MAX_HEALTH;
    startingGold = 0;
}

void AdventureState::EnterLevel(
    int level,
    int health,
    int gold)
{
    currentLevel = std::clamp(
        level,
        1,
        Config::TOTAL_LEVELS
    );

    startingHealth = std::clamp(
        health,
        1,
        Config::PLAYER_MAX_HEALTH
    );

    startingGold = std::max(0, gold);
}

int AdventureState::GetLevel() const
{
    return currentLevel;
}

int AdventureState::GetStartingHealth() const
{
    return startingHealth;
}

int AdventureState::GetStartingGold() const
{
    return startingGold;
}

int AdventureState::CalculateTotalGold(
    int combatGold,
    int itemGold) const
{
    return startingGold +
           std::max(0, combatGold) +
           std::max(0, itemGold);
}
