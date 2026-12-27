#include "Merchant.h"

#include <cmath>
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
    Equipment equipment;

    int gold = 1000;
    int health = 50;

    using S = ShopItem;
    using R = PurchaseResult;

    Check(
        equipment.AttackDamage() == 20,
        "Default attack damage"
    );

    Check(
        equipment.MaxHealth() == 100,
        "Default maximum health"
    );

    Check(
        Merchant::Purchase(
            S::HEALTH_POTION,
            1, gold, health, equipment
        ) == R::SUCCESS &&
        health == 75 &&
        gold == 975,
        "Health potion purchase"
    );

    Check(
        Merchant::Purchase(
            S::GREATER_HEALING,
            1, gold, health, equipment
        ) == R::SUCCESS &&
        health == 100 &&
        gold == 930,
        "Healing capped at maximum health"
    );

    Check(
        Merchant::Purchase(
            S::HEALTH_POTION,
            1, gold, health, equipment
        ) == R::FULL_HEALTH &&
        gold == 930,
        "Full-health purchase rejected"
    );

    Check(
        Merchant::Purchase(
            S::STEEL_SWORD,
            1, gold, health, equipment
        ) == R::SUCCESS &&
        equipment.AttackDamage() == 25 &&
        gold == 830,
        "Steel sword upgrade"
    );

    Check(
        Merchant::Purchase(
            S::STEEL_SWORD,
            1, gold, health, equipment
        ) == R::ALREADY_OWNED &&
        gold == 830,
        "Duplicate purchase rejected"
    );

    Check(
        Merchant::Purchase(
            S::ENCHANTED_SWORD,
            2, gold, health, equipment
        ) == R::LOCKED &&
        gold == 830,
        "Advanced weapon remains locked"
    );

    Check(
        Merchant::Purchase(
            S::ENCHANTED_SWORD,
            4, gold, health, equipment
        ) == R::SUCCESS &&
        equipment.AttackDamage() == 35 &&
        gold == 580,
        "Advanced sword replaces previous bonus"
    );

    Check(
        Merchant::Purchase(
            S::REINFORCED_ARMOR,
            2, gold, health, equipment
        ) == R::SUCCESS &&
        equipment.DamageReduction() == 15 &&
        gold == 460,
        "Reinforced armor upgrade"
    );

    Check(
        Merchant::Purchase(
            S::LEGENDARY_ARMOR,
            5, gold, health, equipment
        ) == R::SUCCESS &&
        equipment.DamageReduction() == 30 &&
        gold == 160,
        "Legendary armor replaces previous bonus"
    );

    Check(
        Merchant::Purchase(
            S::VITALITY,
            2, gold, health, equipment
        ) == R::SUCCESS &&
        equipment.MaxHealth() == 120 &&
        health == 120 &&
        gold == 10,
        "Vitality increases maximum and current health"
    );

    Check(
        Merchant::Purchase(
            S::SWIFT_BOOTS,
            2, gold, health, equipment
        ) == R::INSUFFICIENT_GOLD &&
        gold == 10 &&
        !equipment.swiftBoots,
        "Insufficient gold purchase rejected"
    );

    gold = 80;

    Check(
        Merchant::Purchase(
            S::SWIFT_BOOTS,
            2, gold, health, equipment
        ) == R::SUCCESS &&
        std::abs(
            equipment.MovementSpeed() - 242.0f
        ) < 0.01f &&
        gold == 0,
        "Movement speed upgrade"
    );

    Check(
        Merchant::Purchase(
            S::STEEL_SWORD,
            5, gold, health, equipment
        ) == R::ALREADY_OWNED &&
        equipment.AttackDamage() == 35,
        "Equipment downgrade rejected"
    );

    std::cout << "\n============================\n";

    if (failures == 0)
    {
        std::cout
            << "ALL MERCHANT VALIDATIONS PASSED\n";
    }
    else
    {
        std::cout << failures
                  << " VALIDATION FAILURES\n";
    }

    return failures == 0 ? 0 : 1;
}
