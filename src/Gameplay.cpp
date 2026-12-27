#include "Gameplay.h"
#include "Config.h"
#include "Theme.h"
#include "FontManager.h"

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
}

Gameplay::Gameplay()
    : arena{60, 130, 1160, 500},
      elapsedTime(0.0f)
{
    Reset();
}

void Gameplay::Reset()
{
    elapsedTime = 0.0f;

    player.Reset(
        Vector2{
            arena.x + arena.width / 2.0f,
            arena.y + arena.height / 2.0f
        }
    );
}

void Gameplay::Update(float deltaTime)
{
    deltaTime = std::clamp(
        deltaTime, 0.0f, 0.05f
    );

    elapsedTime += deltaTime;

    player.Update(deltaTime, arena);
}

bool Gameplay::IsPlayerAlive() const
{
    return player.IsAlive();
}

void Gameplay::DrawDungeon() const
{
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

    DrawRectangleRec(
        arena,
        Theme::FLOOR
    );

    int columns =
        static_cast<int>(arena.width) / TILE;

    int rows =
        static_cast<int>(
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

            Color stone{
                static_cast<unsigned char>(shade),
                static_cast<unsigned char>(shade + 2),
                static_cast<unsigned char>(shade + 7),
                255
            };

            DrawRectangleRec(
                Rectangle{
                    x + 1,
                    y + 1,
                    TILE - 2.0f,
                    tileHeight - 2.0f
                },
                stone
            );

            DrawLineEx(
                Vector2{x + 3, y + 3},
                Vector2{x + TILE - 3, y + 3},
                1.0f,
                Fade(WHITE, 0.055f)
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

    // Top and bottom stone walls.
    for (int col = 0; col < columns; ++col)
    {
        float x = arena.x + col * TILE;

        Rectangle top{
            x,
            arena.y - 20,
            TILE - 2.0f,
            20
        };

        Rectangle bottom{
            x,
            arena.y + arena.height,
            TILE - 2.0f,
            20
        };

        DrawRectangleRec(top, Theme::STONE);
        DrawRectangleRec(bottom, Theme::STONE);

        DrawRectangleLinesEx(
            top, 1.0f, Theme::BACKGROUND
        );

        DrawRectangleLinesEx(
            bottom, 1.0f, Theme::BACKGROUND
        );
    }

    // Side walls.
    DrawRectangleRec(
        Rectangle{
            arena.x - 20,
            arena.y,
            20,
            arena.height
        },
        Theme::STONE
    );

    DrawRectangleRec(
        Rectangle{
            arena.x + arena.width,
            arena.y,
            20,
            arena.height
        },
        Theme::STONE
    );

    DrawRectangleLinesEx(
        outerWall,
        2.0f,
        Theme::GOLD_DARK
    );

    // Soft shadows around the room.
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

    // Decorative entrance.
    DrawRectangleRec(
        Rectangle{590, 110, 100, 22},
        Color{70, 46, 28, 255}
    );

    DrawRectangleLinesEx(
        Rectangle{590, 110, 100, 22},
        2.0f,
        Theme::GOLD_DARK
    );

    for (int i = 0; i < 5; ++i)
    {
        DrawRectangle(
            600 + i * 19,
            111,
            3,
            20,
            Color{35, 28, 23, 255}
        );
    }

    DrawTorch(100, 155);
    DrawTorch(1180, 155);
    DrawTorch(100, 600);
    DrawTorch(1180, 600);
}

void Gameplay::DrawTorch(float x, float y) const
{
    float flicker =
        0.90f +
        std::sin(elapsedTime * 9.0f + x) * 0.08f;

    DrawCircleGradient(
        Vector2{x, y},
        155.0f * flicker,
        Fade(Theme::TORCH, 0.20f),
        BLANK
    );

    DrawCircleGradient(
        Vector2{x, y},
        55.0f * flicker,
        Fade(Theme::GOLD_LIGHT, 0.25f),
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
        Color{240, 100, 20, 255}
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y - 7),
        4, 10 * flicker,
        Color{255, 226, 139, 255}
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
        24,
        1.0f,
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
        healthBar,
        2.0f,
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

    FontManager::DrawCentered(
        "The Forgotten Dungeon",
        640, 12, 30,
        Theme::ACCENT_GOLD,
        true
    );

    FontManager::DrawCentered(
        "LEVEL 01  |  TRAINING GROUNDS",
        640, 52, 17,
        Theme::TEXT_SECONDARY
    );

    // Coin display.
    DrawCircleV(
        Vector2{1085, 29},
        12,
        Theme::GOLD_DARK
    );

    DrawCircleV(
        Vector2{1085, 29},
        9,
        Theme::ACCENT_GOLD
    );

    FontManager::Draw(
        "000",
        1107, 16, 25,
        Theme::GOLD_LIGHT
    );

    FontManager::Draw(
        "Coins",
        1107, 48, 16,
        Theme::TEXT_SECONDARY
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
        300, 675, 17,
        Theme::TEXT_SECONDARY
    );

    FontManager::Draw(
        "Esc - Pause",
        500, 675, 17,
        Theme::TEXT_SECONDARY
    );

    const char* status = player.IsAttacking()
        ? "ATTACKING"
        : "TRAINING GROUNDS";

    FontManager::Draw(
        status,
        1240 - FontManager::Measure(status, 17),
        675, 17,
        Theme::GOLD_LIGHT
    );
}

void Gameplay::Draw() const
{
    DrawDungeon();

    player.Draw();

    DrawHUD();
    DrawFooter();
}
