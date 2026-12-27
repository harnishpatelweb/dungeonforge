#include "AdventureState.h"
#include "Merchant.h"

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
}

int main()
{
    AdventureState adventure;

    Check(
        adventure.GetLevel() == 1 &&
        adventure.GetStartingHealth() == 100 &&
        adventure.GetStartingGold() == 0,
        "Default adventure checkpoint"
    );

    Equipment equipment;

    equipment.sword = SwordTier::ENCHANTED;
    equipment.armor = ArmorTier::REINFORCED;
    equipment.vitality = true;
    equipment.swiftBoots = true;

    adventure.EnterLevel(
        5, 115, 300, equipment
    );

    Check(
        adventure.GetLevel() == 5,
        "Correct chamber checkpoint"
    );

    Check(
        adventure.GetStartingHealth() == 115,
        "Upgraded health preserved above 100"
    );

    Check(
        adventure.GetStartingGold() == 300,
        "Remaining gold preserved"
    );

    Check(
        adventure.GetStartingEquipment()
            .AttackDamage() == 35,
        "Sword upgrade preserved"
    );

    Check(
        adventure.GetStartingEquipment()
            .DamageReduction() == 15,
        "Armor upgrade preserved"
    );

    Check(
        adventure.GetStartingEquipment().swiftBoots,
        "Movement upgrade preserved"
    );

    Check(
        adventure.CalculateTotalGold(40, 25) == 365,
        "Adventure reward calculation"
    );

    adventure.EnterLevel(
        6, 150, 365, equipment
    );

    Check(
        adventure.GetStartingHealth() == 120,
        "Health capped at upgraded maximum"
    );

    adventure.Reset();

    Check(
        adventure.GetLevel() == 1 &&
        adventure.GetStartingHealth() == 100 &&
        adventure.GetStartingGold() == 0,
        "New adventure resets checkpoint"
    );

    Check(
        adventure.GetStartingEquipment()
            .AttackDamage() == 20 &&
        adventure.GetStartingEquipment()
            .DamageReduction() == 0 &&
        !adventure.GetStartingEquipment().vitality &&
        !adventure.GetStartingEquipment().swiftBoots,
        "New adventure resets equipment"
    );

    std::cout << "\n============================\n";

    if (failures == 0)
        std::cout << "ALL ADVENTURE VALIDATIONS PASSED\n";
    else
        std::cout << failures << " VALIDATION FAILURES\n";

    return failures == 0 ? 0 : 1;
}
