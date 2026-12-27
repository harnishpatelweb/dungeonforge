#pragma once

namespace Config
{
    inline constexpr int SCREEN_WIDTH = 1280;
    inline constexpr int SCREEN_HEIGHT = 720;
    inline constexpr int TARGET_FPS = 60;

    inline constexpr const char* WINDOW_TITLE = "DungeonForge";
    inline constexpr const char* VERSION = "0.6.0";

    inline constexpr float PLAYER_SPEED = 220.0f;
    inline constexpr int PLAYER_MAX_HEALTH = 100;
    inline constexpr int PLAYER_ATTACK_DAMAGE = 20;

    inline constexpr int TILE_SIZE = 32;
    inline constexpr int TOTAL_LEVELS = 3;
}
