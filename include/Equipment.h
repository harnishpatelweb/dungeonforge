#pragma once

#include "Config.h"

enum class SwordTier
{
    BASIC,
    STEEL,
    ENCHANTED
};

enum class ArmorTier
{
    BASIC,
    REINFORCED,
    LEGENDARY
};

struct Equipment
{
    SwordTier sword = SwordTier::BASIC;
    ArmorTier armor = ArmorTier::BASIC;

    bool vitality = false;
    bool swiftBoots = false;

    int AttackDamage() const
    {
        switch (sword)
        {
            case SwordTier::STEEL:
                return Config::PLAYER_ATTACK_DAMAGE + 5;

            case SwordTier::ENCHANTED:
                return Config::PLAYER_ATTACK_DAMAGE + 15;

            default:
                return Config::PLAYER_ATTACK_DAMAGE;
        }
    }

    int DamageReduction() const
    {
        switch (armor)
        {
            case ArmorTier::REINFORCED:
                return 15;

            case ArmorTier::LEGENDARY:
                return 30;

            default:
                return 0;
        }
    }

    int MaxHealth() const
    {
        return Config::PLAYER_MAX_HEALTH +
            (vitality ? 20 : 0);
    }

    float MovementSpeed() const
    {
        return Config::PLAYER_SPEED *
            (swiftBoots ? 1.10f : 1.0f);
    }

    const char* SwordName() const
    {
        switch (sword)
        {
            case SwordTier::STEEL:
                return "Steel Sword";

            case SwordTier::ENCHANTED:
                return "Enchanted Sword";

            default:
                return "Iron Sword";
        }
    }

    const char* ArmorName() const
    {
        switch (armor)
        {
            case ArmorTier::REINFORCED:
                return "Reinforced Armor";

            case ArmorTier::LEGENDARY:
                return "Legendary Armor";

            default:
                return "Basic Armor";
        }
    }
};
