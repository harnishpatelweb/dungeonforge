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

    startingEquipment = Equipment{};
}

void AdventureState::EnterLevel(
    int level,
    int health,
    int gold,
    const Equipment& equipment)
{
    currentLevel = std::clamp(
        level,
        1,
        Config::TOTAL_LEVELS
    );

    startingEquipment = equipment;

    startingHealth = std::clamp(
        health,
        1,
        startingEquipment.MaxHealth()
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

const Equipment&
AdventureState::GetStartingEquipment() const
{
    return startingEquipment;
}

int AdventureState::CalculateTotalGold(
    int combatGold,
    int itemGold) const
{
    return startingGold +
           std::max(0, combatGold) +
           std::max(0, itemGold);
}
