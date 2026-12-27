
#pragma once

#include "raylib.h"

namespace Theme
{
    // Background colors
    inline constexpr Color BACKGROUND = {12, 14, 20, 255};
    inline constexpr Color SURFACE = {22, 25, 34, 255};
    inline constexpr Color PANEL = {30, 34, 44, 255};

    // Accent colors
    inline constexpr Color ACCENT_GOLD = {218, 178, 104, 255};
    inline constexpr Color GOLD_LIGHT = {247, 214, 145, 255};
    inline constexpr Color GOLD_DARK = {135, 100, 49, 255};

    // Typography
    inline constexpr Color TEXT_PRIMARY = {235, 232, 225, 255};
    inline constexpr Color TEXT_SECONDARY = {145, 150, 165, 255};
    inline constexpr Color TEXT_MUTED = {85, 91, 106, 255};

    // Gameplay colors
    inline constexpr Color HEALTH = {194, 58, 65, 255};
    inline constexpr Color SUCCESS = {76, 165, 108, 255};
    inline constexpr Color DANGER = {220, 65, 65, 255};
    inline constexpr Color MANA = {72, 120, 190, 255};

    // Dungeon environment
    inline constexpr Color STONE = {56, 59, 70, 255};
    inline constexpr Color FLOOR = {35, 38, 47, 255};
    inline constexpr Color TORCH = {255, 145, 48, 255};
}
