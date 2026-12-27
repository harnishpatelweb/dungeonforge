#pragma once

namespace Config
{
    inline constexpr int SCREEN_WIDTH = 1280;
    inline constexpr int SCREEN_HEIGHT = 720;
    inline constexpr int TARGET_FPS = 60;

    inline constexpr const char* WINDOW_TITLE = "DungeonForge";
    inline constexpr const char* VERSION = "0.8.0";

    inline constexpr float PLAYER_SPEED = 220.0f;
    inline constexpr int PLAYER_MAX_HEALTH = 100;
    inline constexpr int PLAYER_ATTACK_DAMAGE = 20;

    inline constexpr int TILE_SIZE = 32;
    inline constexpr int TOTAL_LEVELS = 8;

    inline constexpr int POTION_HEAL_AMOUNT = 25;
    inline constexpr int COIN_PICKUP_VALUE = 5;
    inline constexpr int CHEST_COIN_REWARD = 25;

    inline constexpr float ITEM_PICKUP_RADIUS = 32.0f;
    inline constexpr float INTERACTION_RADIUS = 65.0f;
}
