#pragma once

#include <algorithm>

namespace BossRules
{
    inline constexpr int MAX_HEALTH = 600;
    inline constexpr int GOLD_REWARD = 300;

    inline constexpr int WRATH_THRESHOLD = 400;
    inline constexpr int FINAL_THRESHOLD = 200;

    enum class Phase
    {
        AWAKENING,
        WRATH,
        FINAL_STAND,
        DEFEATED
    };

    struct Stats
    {
        int damage;
        float speed;
        float attackRadius;
        float windup;
        float recovery;
    };

    inline Phase GetPhase(int health)
    {
        if (health <= 0)
            return Phase::DEFEATED;

        if (health > WRATH_THRESHOLD)
            return Phase::AWAKENING;

        if (health > FINAL_THRESHOLD)
            return Phase::WRATH;

        return Phase::FINAL_STAND;
    }

    inline Stats GetStats(Phase phase)
    {
        switch (phase)
        {
            case Phase::AWAKENING:
                return {18, 85, 85, 1.10f, 1.8f};

            case Phase::WRATH:
                return {24, 105, 110, 0.95f, 1.5f};

            case Phase::FINAL_STAND:
                return {30, 125, 140, 0.80f, 1.2f};

            default:
                return {0, 0, 0, 0, 0};
        }
    }

    inline const char* PhaseName(Phase phase)
    {
        switch (phase)
        {
            case Phase::AWAKENING:
                return "I - The Awakening";

            case Phase::WRATH:
                return "II - The King's Wrath";

            case Phase::FINAL_STAND:
                return "III - The Final Stand";

            default:
                return "The King Has Fallen";
        }
    }

    inline int ApplyDamage(int health, int damage)
    {
        health = std::clamp(
            health, 0, MAX_HEALTH
        );

        return health -
            std::min(health, std::max(0, damage));
    }
}
