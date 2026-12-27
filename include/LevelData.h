#pragma once

#include "raylib.h"
#include <array>
#include <algorithm>

enum class EnvironmentType
{
    STONE,
    CRYPT,
    PRISON,
    POISON,
    ICE,
    SHADOW,
    FIRE,
    THRONE
};

struct LevelDefinition
{
    const char* name;
    const char* difficulty;
    EnvironmentType environment;

    Color stone;
    Color torch;

    int enemyCount;
    int potionCount;
};

namespace LevelData
{
    inline constexpr std::array<LevelDefinition, 8> LEVELS{{
        {
            "The Forgotten Dungeon",
            "Beginner",
            EnvironmentType::STONE,
            {69, 72, 83, 255},
            {255, 150, 45, 255},
            3, 2
        },
        {
            "The Hollow Crypt",
            "Easy",
            EnvironmentType::CRYPT,
            {53, 72, 66, 255},
            {70, 210, 140, 255},
            4, 2
        },
        {
            "The Forsaken Prison",
            "Moderate",
            EnvironmentType::PRISON,
            {55, 69, 88, 255},
            {85, 150, 235, 255},
            5, 2
        },
        {
            "The Venomous Caverns",
            "Moderate",
            EnvironmentType::POISON,
            {65, 78, 43, 255},
            {155, 225, 65, 255},
            6, 3
        },
        {
            "The Frozen Catacombs",
            "Challenging",
            EnvironmentType::ICE,
            {72, 103, 126, 255},
            {100, 215, 255, 255},
            7, 3
        },
        {
            "The Shadow Labyrinth",
            "Hard",
            EnvironmentType::SHADOW,
            {58, 45, 80, 255},
            {155, 85, 240, 255},
            8, 3
        },
        {
            "The Infernal Sanctum",
            "Very Hard",
            EnvironmentType::FIRE,
            {83, 57, 57, 255},
            {245, 65, 35, 255},
            10, 4
        },
        {
            "The Fallen King's Throne",
            "Boss",
            EnvironmentType::THRONE,
            {65, 59, 49, 255},
            {235, 185, 75, 255},
            4, 3
        }
    }};

    inline const LevelDefinition& Get(int level)
    {
        int index = std::clamp(level, 1, 8) - 1;
        return LEVELS[index];
    }
}
