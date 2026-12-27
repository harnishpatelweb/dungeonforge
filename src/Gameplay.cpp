#include "Gameplay.h"
#include "Config.h"
#include "Theme.h"
#include "FontManager.h"
#include "LevelSelector.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace
{
    constexpr int TILE = 40;

    float Noise(int x, int y)
    {
        std::uint32_t n =
            static_cast<std::uint32_t>(x) * 374761393u +
            static_cast<std::uint32_t>(y) * 668265263u;

        n = (n ^ (n >> 13)) * 1274126177u;

        return static_cast<float>(n & 1023u) / 1023.0f;
    }

    Color LevelLight(int level)
    {
        switch (level)
        {
            case 2:
                return Color{70, 210, 140, 255};

            case 3:
                return Color{245, 65, 35, 255};

            default:
                return Theme::TORCH;
        }
    }

    Color LevelStone(int level, int shade)
    {
        if (level == 2)
        {
            return Color{
                static_cast<unsigned char>(shade - 5),
                static_cast<unsigned char>(shade + 7),
                static_cast<unsigned char>(shade + 2),
                255
            };
        }

        if (level == 3)
        {
            return Color{
                static_cast<unsigned char>(shade + 12),
                static_cast<unsigned char>(shade - 3),
                static_cast<unsigned char>(shade),
                255
            };
        }

        return Color{
            static_cast<unsigned char>(shade),
            static_cast<unsigned char>(shade + 2),
            static_cast<unsigned char>(shade + 7),
            255
        };
    }
}

Gameplay::Gameplay()
    : elapsedTime(0.0f)
{
    Reset();
}

void Gameplay::Reset()
{
    LoadLevel(1);
}

void Gameplay::LoadLevel(int level)
{
    dungeon.LoadLevel(level);

    elapsedTime = 0.0f;

    player.Reset(
        dungeon.GetSpawnPosition()
    );

    combat.Reset(dungeon);
}

void Gameplay::Update(float deltaTime)
{
    deltaTime = std::clamp(
        deltaTime, 0.0f, 0.05f
    );

    int selectedLevel = LevelSelector::Update(
        dungeon.GetLevel()
    );

    if (selectedLevel != dungeon.GetLevel())
    {
        LoadLevel(selectedLevel);
        return;
    }

    elapsedTime += deltaTime;

    player.Update(deltaTime, dungeon);

    combat.Update(
        deltaTime,
        player,
        dungeon
    );
}

bool Gameplay::IsPlayerAlive() const
{
    return player.IsAlive();
}

void Gameplay::DrawDungeon() const
{
    Rectangle arena = dungeon.GetArena();

    int level = dungeon.GetLevel();

    DrawRectangleGradientV(
        0, 0,
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        Theme::SURFACE,
        Theme::BACKGROUND
    );

    Rectangle outerWall{
        arena.x - 20,
        arena.y - 20,
        arena.width + 40,
        arena.height + 40
    };

    DrawRectangleRec(
        outerWall,
        Color{15, 16, 21, 255}
    );

    DrawRectangleRec(arena, Theme::FLOOR);

    int columns =
        static_cast<int>(arena.width) / TILE;

    int rows = static_cast<int>(
        std::ceil(arena.height / TILE)
    );

    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < columns; ++col)
        {
            float x = arena.x + col * TILE;
            float y = arena.y + row * TILE;

            float tileHeight = std::min(
                static_cast<float>(TILE),
                arena.y + arena.height - y
            );

            int shade = 35 +
                static_cast<int>(
                    Noise(col, row) * 13
                );

            DrawRectangleRec(
                Rectangle{
                    x + 1,
                    y + 1,
                    TILE - 2.0f,
                    tileHeight - 2.0f
                },
                LevelStone(level, shade)
            );

            DrawLineEx(
                Vector2{x + 3, y + 3},
                Vector2{x + TILE - 3, y + 3},
                1.0f,
                Fade(WHITE, 0.065f)
            );

            for (int i = 0; i < 4; ++i)
            {
                float px = x + 4 +
                    Noise(col + i, row + 12) *
                    (TILE - 8);

                float py = y + 4 +
                    Noise(row + i, col + 7) *
                    (tileHeight - 8);

                DrawCircleV(
                    Vector2{px, py},
                    0.8f,
                    Fade(BLACK, 0.2f)
                );
            }

            if (Noise(col + 20, row + 30) > 0.86f)
            {
                DrawLineEx(
                    Vector2{x + 8, y + 4},
                    Vector2{x + 15, y + 12},
                    1.0f,
                    Fade(BLACK, 0.3f)
                );
            }
        }
    }

    Color wallColor = LevelStone(level, 65);

    for (int col = 0; col < columns; ++col)
    {
        float x = arena.x + col * TILE;

        Rectangle top{
            x, arena.y - 20,
            TILE - 2.0f, 20
        };

        Rectangle bottom{
            x, arena.y + arena.height,
            TILE - 2.0f, 20
        };

        DrawRectangleRec(top, wallColor);
        DrawRectangleRec(bottom, wallColor);

        DrawRectangleLinesEx(
            top, 1, Theme::BACKGROUND
        );

        DrawRectangleLinesEx(
            bottom, 1, Theme::BACKGROUND
        );
    }

    DrawRectangleRec(
        Rectangle{
            arena.x - 20,
            arena.y,
            20,
            arena.height
        },
        wallColor
    );

    DrawRectangleRec(
        Rectangle{
            arena.x + arena.width,
            arena.y,
            20,
            arena.height
        },
        wallColor
    );

    DrawRectangleLinesEx(
        outerWall,
        2.0f,
        Theme::GOLD_DARK
    );

    DrawRectangleGradientV(
        60, 130, 1160, 85,
        Fade(BLACK, 0.5f),
        BLANK
    );

    DrawRectangleGradientV(
        60, 545, 1160, 85,
        BLANK,
        Fade(BLACK, 0.45f)
    );

    DrawRectangleGradientH(
        60, 130, 100, 500,
        Fade(BLACK, 0.45f),
        BLANK
    );

    DrawRectangleGradientH(
        1120, 130, 100, 500,
        BLANK,
        Fade(BLACK, 0.45f)
    );

    dungeon.Draw(elapsedTime);

    DrawTorch(100, 155);
    DrawTorch(1180, 155);
    DrawTorch(100, 600);
    DrawTorch(1180, 600);
}

void Gameplay::DrawTorch(float x, float y) const
{
    Color light = LevelLight(
        dungeon.GetLevel()
    );

    float flicker =
        0.90f +
        std::sin(elapsedTime * 9.0f + x) * 0.08f;

    DrawCircleGradient(
        Vector2{x, y},
        175.0f * flicker,
        Fade(light, 0.25f),
        BLANK
    );

    DrawCircleGradient(
        Vector2{x, y},
        65.0f * flicker,
        Fade(light, 0.30f),
        BLANK
    );

    DrawRectangleRec(
        Rectangle{x - 5, y, 10, 22},
        Color{65, 43, 28, 255}
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y),
        11, 5,
        Color{95, 65, 35, 255}
    );

    float sway =
        std::sin(elapsedTime * 6.0f + x) * 3;

    DrawEllipse(
        static_cast<int>(x + sway),
        static_cast<int>(y - 12),
        8, 16 * flicker,
        light
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y - 7),
        4, 10 * flicker,
        Color{255, 235, 180, 255}
    );
}

void Gameplay::DrawHUD() const
{
    DrawRectangle(
        0, 0,
        Config::SCREEN_WIDTH, 90,
        Theme::PANEL
    );

    DrawRectangle(
        0, 88,
        Config::SCREEN_WIDTH, 2,
        Theme::GOLD_DARK
    );

    DrawTextEx(
        FontManager::Title(),
        "DUNGEONFORGE",
        Vector2{30, 10},
        24, 1.0f,
        Theme::ACCENT_GOLD
    );

    // Player health bar.
    Rectangle healthBar{30, 45, 260, 25};

    float healthRatio =
        static_cast<float>(player.GetHealth()) /
        player.GetMaxHealth();

    healthRatio = std::clamp(
        healthRatio, 0.0f, 1.0f
    );

    DrawRectangleRec(
        healthBar,
        Color{65, 25, 31, 255}
    );

    if (healthRatio > 0.0f)
    {
        DrawRectangleGradientV(
            33, 48,
            static_cast<int>(254 * healthRatio),
            19,
            Color{218, 74, 80, 255},
            Color{130, 31, 40, 255}
        );
    }

    DrawRectangleLinesEx(
        healthBar, 2,
        Theme::GOLD_DARK
    );

    FontManager::DrawCentered(
        TextFormat(
            "%d / %d HP",
            player.GetHealth(),
            player.GetMaxHealth()
        ),
        160, 47, 18,
        Theme::TEXT_PRIMARY
    );

    // Dungeon title and current level.
    FontManager::DrawCentered(
        dungeon.GetName(),
        640, 12, 30,
        Theme::ACCENT_GOLD,
        true
    );

    FontManager::DrawCentered(
        TextFormat(
            "LEVEL %02d / %02d",
            dungeon.GetLevel(),
            Config::TOTAL_LEVELS
        ),
        640, 52, 18,
        Theme::TEXT_SECONDARY
    );

    // Live enemy counter.
    int remaining = combat.GetRemainingEnemies();
    int total = combat.GetTotalEnemies();

    FontManager::Draw(
        TextFormat(
            "Enemies: %d / %d",
            remaining,
            total
        ),
        910, 16, 18,
        remaining == 0
            ? Theme::SUCCESS
            : Theme::TEXT_PRIMARY
    );

    FontManager::Draw(
        dungeon.IsExitUnlocked()
            ? "EXIT OPEN"
            : "EXIT LOCKED",
        910, 49, 16,
        dungeon.IsExitUnlocked()
            ? Theme::SUCCESS
            : Theme::GOLD_LIGHT
    );

    // Functional coin display.
    DrawCircleV(
        Vector2{1110, 29},
        12,
        Theme::GOLD_DARK
    );

    DrawCircleV(
        Vector2{1110, 29},
        9,
        Theme::ACCENT_GOLD
    );

    FontManager::Draw(
        TextFormat("%03d", combat.GetCoins()),
        1132, 16, 25,
        Theme::GOLD_LIGHT
    );

    FontManager::Draw(
        "Coins",
        1132, 48, 16,
        Theme::TEXT_SECONDARY
    );

    // Current combat objective.
    const char* objective =
        dungeon.IsExitUnlocked()
        ? "DUNGEON CLEARED - All enemies defeated"
        : "Defeat all enemies to unlock the exit";

    FontManager::DrawCentered(
        objective,
        640, 93, 15,
        dungeon.IsExitUnlocked()
            ? Theme::SUCCESS
            : Theme::GOLD_LIGHT
    );
}

void Gameplay::DrawFooter() const
{
    FontManager::Draw(
        "WASD / Arrows - Move",
        40, 675, 17,
        Theme::TEXT_SECONDARY
    );

    FontManager::Draw(
        "Space - Attack",
        275, 675, 17,
        Theme::TEXT_SECONDARY
    );

    FontManager::Draw(
        "Esc - Pause",
        450, 675, 17,
        Theme::TEXT_SECONDARY
    );

    LevelSelector::Draw(
        dungeon.GetLevel()
    );
}

void Gameplay::Draw() const
{
    DrawDungeon();

    player.Draw();

    combat.Draw();

    DrawHUD();
    DrawFooter();
}
