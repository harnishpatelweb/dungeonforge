#pragma once

#include "Config.h"
#include "Equipment.h"

class AdventureState
{
public:
    AdventureState();

    void Reset();

    void EnterLevel(
        int level,
        int health,
        int gold,
        const Equipment& equipment = Equipment{}
    );

    int GetLevel() const;
    int GetStartingHealth() const;
    int GetStartingGold() const;

    const Equipment& GetStartingEquipment() const;

    int CalculateTotalGold(
        int combatGold,
        int itemGold
    ) const;

private:
    int currentLevel;
    int startingHealth;
    int startingGold;

    Equipment startingEquipment;
};
