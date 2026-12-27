#include "LevelData.h"
#include "Dungeon.h"
#include "Config.h"
#include "Theme.h"
#include "FontManager.h"

#include <algorithm>
#include <cmath>

Dungeon::Dungeon()
    : currentLevel(1),
      arena{60, 130, 1160, 500},
      exitBounds{590, 130, 100, 30},
      spawnPosition{640, 560},
      exitUnlocked(false)
{
    LoadLevel(1);
}

void Dungeon::LoadLevel(int level)
{
    currentLevel = std::clamp(
        level, 1, Config::TOTAL_LEVELS
    );

    obstacles.clear();

    exitUnlocked = false;

    switch (currentLevel)
    {
        case 1:
            BuildLevelOne();
            break;

        case 2:
            BuildLevelTwo();
            break;

        case 3:
            BuildLevelThree();
            break;

        case 4:
            BuildLevelFour();
            break;

        case 5:
            BuildLevelFive();
            break;

        case 6:
            BuildLevelSix();
            break;

        case 7:
            BuildLevelSeven();
            break;

        case 8:
            BuildLevelEight();
            break;
    }
}

void Dungeon::AddObstacle(
    float x,
    float y,
    float width,
    float height,
    ObstacleType type)
{
    obstacles.push_back(
        Obstacle{
            Rectangle{x, y, width, height},
            type
        }
    );
}

void Dungeon::BuildLevelOne()
{
    spawnPosition = {640, 560};

    exitBounds = {590, 130, 100, 30};

    // Upper stone walls.
    AddObstacle(
        260, 210, 220, 40,
        ObstacleType::WALL
    );

    AddObstacle(
        800, 210, 220, 40,
        ObstacleType::WALL
    );

    // Lower stone walls.
    AddObstacle(
        260, 440, 220, 40,
        ObstacleType::WALL
    );

    AddObstacle(
        800, 440, 220, 40,
        ObstacleType::WALL
    );

    // Central pillars.
    AddObstacle(
        480, 320, 48, 48,
        ObstacleType::PILLAR
    );

    AddObstacle(
        752, 320, 48, 48,
        ObstacleType::PILLAR
    );

    // Wooden crates.
    AddObstacle(
        120, 210, 44, 44,
        ObstacleType::CRATE
    );

    AddObstacle(
        168, 210, 44, 44,
        ObstacleType::CRATE
    );

    AddObstacle(
        1070, 490, 44, 44,
        ObstacleType::CRATE
    );

    // Barrels.
    AddObstacle(
        135, 520, 38, 44,
        ObstacleType::BARREL
    );

    AddObstacle(
        1080, 180, 38, 44,
        ObstacleType::BARREL
    );
}

void Dungeon::BuildLevelTwo()
{
    spawnPosition = {150, 550};

    exitBounds = {1090, 130, 100, 30};

    AddObstacle(
        280, 130, 40, 300,
        ObstacleType::WALL
    );

    AddObstacle(
        500, 330, 40, 300,
        ObstacleType::WALL
    );

    AddObstacle(
        740, 130, 40, 300,
        ObstacleType::WALL
    );

    AddObstacle(
        960, 330, 40, 300,
        ObstacleType::WALL
    );

    AddObstacle(
        390, 210, 48, 48,
        ObstacleType::PILLAR
    );

    AddObstacle(
        620, 480, 48, 48,
        ObstacleType::PILLAR
    );

    AddObstacle(
        850, 210, 48, 48,
        ObstacleType::PILLAR
    );

    AddObstacle(
        110, 180, 44, 44,
        ObstacleType::CRATE
    );

    AddObstacle(
        1100, 530, 38, 44,
        ObstacleType::BARREL
    );
}

void Dungeon::BuildLevelSeven()
{
    spawnPosition = {640, 560};

    exitBounds = {590, 130, 100, 30};

    AddObstacle(
        180, 210, 120, 40,
        ObstacleType::WALL
    );

    AddObstacle(
        980, 210, 120, 40,
        ObstacleType::WALL
    );

    AddObstacle(
        180, 480, 120, 40,
        ObstacleType::WALL
    );

    AddObstacle(
        980, 480, 120, 40,
        ObstacleType::WALL
    );

    AddObstacle(
        350, 240, 60, 60,
        ObstacleType::PILLAR
    );

    AddObstacle(
        870, 240, 60, 60,
        ObstacleType::PILLAR
    );

    AddObstacle(
        350, 450, 60, 60,
        ObstacleType::PILLAR
    );

    AddObstacle(
        870, 450, 60, 60,
        ObstacleType::PILLAR
    );

    AddObstacle(
        120, 350, 44, 44,
        ObstacleType::CRATE
    );

    AddObstacle(
        1110, 350, 44, 44,
        ObstacleType::CRATE
    );
}

bool Dungeon::Collides(Rectangle bounds) const
{
    for (const Obstacle& obstacle : obstacles)
    {
        if (CheckCollisionRecs(
            bounds,
            obstacle.bounds))
        {
            return true;
        }
    }

    if (!exitUnlocked &&
        CheckCollisionRecs(bounds, exitBounds))
    {
        return true;
    }

    return false;
}

int Dungeon::GetLevel() const
{
    return currentLevel;
}

const char* Dungeon::GetName() const
{
    return LevelData::Get(currentLevel).name;
}

Vector2 Dungeon::GetSpawnPosition() const
{
    return spawnPosition;
}

Rectangle Dungeon::GetExitBounds() const
{
    return exitBounds;
}

Rectangle Dungeon::GetArena() const
{
    return arena;
}

const std::vector<Obstacle>&
Dungeon::GetObstacles() const
{
    return obstacles;
}

void Dungeon::SetExitUnlocked(bool unlocked)
{
    exitUnlocked = unlocked;
}

bool Dungeon::IsExitUnlocked() const
{
    return exitUnlocked;
}

void Dungeon::DrawWall(Rectangle bounds) const
{
    DrawRectangleRec(
        Rectangle{
            bounds.x + 5,
            bounds.y + 7,
            bounds.width,
            bounds.height
        },
        Fade(BLACK, 0.45f)
    );

    Color stone = LevelData::Get(currentLevel).stone;

    DrawRectangleRec(bounds, stone);

    DrawRectangleGradientV(
        static_cast<int>(bounds.x),
        static_cast<int>(bounds.y),
        static_cast<int>(bounds.width),
        static_cast<int>(bounds.height),
        Fade(WHITE, 0.12f),
        Fade(BLACK, 0.35f)
    );

    constexpr float brickWidth = 40;
    constexpr float brickHeight = 20;

    for (float y = bounds.y;
         y < bounds.y + bounds.height;
         y += brickHeight)
    {
        DrawLineEx(
            Vector2{bounds.x, y},
            Vector2{
                bounds.x + bounds.width,
                y
            },
            2,
            Fade(BLACK, 0.5f)
        );

        for (float x = bounds.x;
             x < bounds.x + bounds.width;
             x += brickWidth)
        {
            DrawLineEx(
                Vector2{x, y},
                Vector2{
                    x,
                    std::min(
                        y + brickHeight,
                        bounds.y + bounds.height
                    )
                },
                2,
                Fade(BLACK, 0.5f)
            );
        }
    }

    DrawRectangleLinesEx(
        bounds, 2,
        Theme::BACKGROUND
    );

    DrawLineEx(
        Vector2{bounds.x + 2, bounds.y + 2},
        Vector2{
            bounds.x + bounds.width - 2,
            bounds.y + 2
        },
        2,
        Fade(WHITE, 0.13f)
    );
}

void Dungeon::DrawPillar(Rectangle bounds) const
{
    DrawRectangleRec(
        Rectangle{
            bounds.x + 6,
            bounds.y + 8,
            bounds.width,
            bounds.height
        },
        Fade(BLACK, 0.5f)
    );

    DrawRectangleRec(
        bounds,
        Color{55, 58, 68, 255}
    );

    DrawRectangleLinesEx(
        bounds, 2,
        Theme::BACKGROUND
    );

    Rectangle inner{
        bounds.x + 6,
        bounds.y + 6,
        bounds.width - 12,
        bounds.height - 12
    };

    DrawRectangleGradientV(
        static_cast<int>(inner.x),
        static_cast<int>(inner.y),
        static_cast<int>(inner.width),
        static_cast<int>(inner.height),
        Color{105, 108, 119, 255},
        Color{53, 56, 65, 255}
    );

    DrawRectangleLinesEx(
        inner, 2,
        Fade(BLACK, 0.4f)
    );

    DrawPoly(
        Vector2{
            bounds.x + bounds.width / 2,
            bounds.y + bounds.height / 2
        },
        4,
        8,
        0,
        Theme::GOLD_DARK
    );
}

void Dungeon::DrawCrate(Rectangle bounds) const
{
    DrawRectangleRec(
        Rectangle{
            bounds.x + 4,
            bounds.y + 5,
            bounds.width,
            bounds.height
        },
        Fade(BLACK, 0.45f)
    );

    DrawRectangleRec(
        bounds,
        Color{112, 73, 40, 255}
    );

    for (float x = bounds.x + 8;
         x < bounds.x + bounds.width;
         x += 9)
    {
        DrawLineEx(
            Vector2{x, bounds.y},
            Vector2{
                x,
                bounds.y + bounds.height
            },
            2,
            Color{73, 45, 28, 255}
        );
    }

    DrawRectangleLinesEx(
        bounds,
        4,
        Color{66, 41, 25, 255}
    );

    DrawLineEx(
        Vector2{
            bounds.x + 4,
            bounds.y + 4
        },
        Vector2{
            bounds.x + bounds.width - 4,
            bounds.y + bounds.height - 4
        },
        6,
        Color{151, 102, 58, 255}
    );

    DrawLineEx(
        Vector2{
            bounds.x + bounds.width - 4,
            bounds.y + 4
        },
        Vector2{
            bounds.x + 4,
            bounds.y + bounds.height - 4
        },
        6,
        Color{151, 102, 58, 255}
    );
}

void Dungeon::DrawBarrel(Rectangle bounds) const
{
    float x = bounds.x + bounds.width / 2;
    float y = bounds.y + bounds.height / 2;

    DrawEllipse(
        static_cast<int>(x + 4),
        static_cast<int>(y + 5),
        bounds.width / 2,
        bounds.height / 2,
        Fade(BLACK, 0.45f)
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y),
        bounds.width / 2,
        bounds.height / 2,
        Color{117, 75, 39, 255}
    );

    for (int i = -2; i <= 2; ++i)
    {
        DrawLineEx(
            Vector2{x + i * 5.0f, y - 16},
            Vector2{x + i * 5.0f, y + 16},
            1.5f,
            Color{78, 48, 27, 255}
        );
    }

    DrawRectangleRec(
        Rectangle{x - 18, y - 11, 36, 5},
        Color{58, 61, 67, 255}
    );

    DrawRectangleRec(
        Rectangle{x - 18, y + 8, 36, 5},
        Color{58, 61, 67, 255}
    );

    DrawEllipseLines(
        static_cast<int>(x),
        static_cast<int>(y),
        bounds.width / 2,
        bounds.height / 2,
        Color{48, 32, 23, 255}
    );
}

void Dungeon::DrawObstacle(
    const Obstacle& obstacle) const
{
    switch (obstacle.type)
    {
        case ObstacleType::WALL:
            DrawWall(obstacle.bounds);
            break;

        case ObstacleType::PILLAR:
            DrawPillar(obstacle.bounds);
            break;

        case ObstacleType::CRATE:
            DrawCrate(obstacle.bounds);
            break;

        case ObstacleType::BARREL:
            DrawBarrel(obstacle.bounds);
            break;
    }
}

void Dungeon::DrawExit(float elapsedTime) const
{
    float x = exitBounds.x;
    float y = exitBounds.y;
    float w = exitBounds.width;

    Vector2 center{
        x + w / 2.0f,
        y + 15
    };

    Color stone{76, 78, 88, 255};
    Color darkStone{34, 36, 44, 255};

    // Stone doorway frame.
    DrawRectangleRec(
        Rectangle{x - 10, y - 18, w + 20, 58},
        darkStone
    );

    DrawRectangleRec(
        Rectangle{x - 10, y - 18, 12, 58},
        stone
    );

    DrawRectangleRec(
        Rectangle{x + w - 2, y - 18, 12, 58},
        stone
    );

    DrawRectangleRec(
        Rectangle{x - 10, y - 18, w + 20, 12},
        stone
    );

    DrawRectangleLinesEx(
        Rectangle{x - 10, y - 18, w + 20, 58},
        2,
        Theme::GOLD_DARK
    );

    if (exitUnlocked)
    {
        float pulse =
            0.20f +
            std::sin(elapsedTime * 3.0f) * 0.07f;

        Color portalLight{65, 205, 145, 255};

        DrawCircleGradient(
            center,
            95,
            Fade(portalLight, pulse),
            BLANK
        );

        // Dark passage behind the open gate.
        DrawRectangleGradientV(
            static_cast<int>(x + 2),
            static_cast<int>(y - 6),
            static_cast<int>(w - 4),
            46,
            Color{5, 10, 12, 255},
            Color{22, 65, 48, 255}
        );

        DrawRectangleLinesEx(
            Rectangle{x + 2, y - 6, w - 4, 46},
            2,
            Fade(portalLight, 0.8f)
        );

        // Glowing threshold.
        DrawRectangleRec(
            Rectangle{x + 4, y + 35, w - 8, 5},
            Fade(portalLight, 0.65f)
        );

        // Floating magical particles.
        for (int i = 0; i < 6; ++i)
        {
            float px = center.x +
                std::sin(elapsedTime * 1.5f + i) * 38;

            float py = center.y +
                std::cos(elapsedTime * 2.0f + i) * 20;

            DrawCircleV(
                Vector2{px, py},
                1.8f,
                Fade(portalLight, 0.65f)
            );
        }
    }
    else
    {
        // Closed wooden gate.
        DrawRectangleRec(
            Rectangle{x + 2, y - 6, w - 4, 46},
            Color{92, 59, 32, 255}
        );

        for (int i = 1; i < 6; ++i)
        {
            float px = x + i * w / 6.0f;

            DrawLineEx(
                Vector2{px, y - 6},
                Vector2{px, y + 40},
                3,
                Color{49, 31, 20, 255}
            );
        }

        DrawRectangleRec(
            Rectangle{x + 2, y + 3, w - 4, 5},
            Theme::GOLD_DARK
        );

        DrawRectangleRec(
            Rectangle{x + 2, y + 29, w - 4, 5},
            Theme::GOLD_DARK
        );

        // Lock.
        DrawRing(
            Vector2{center.x, center.y - 5},
            5, 8,
            180, 360, 20,
            Theme::ACCENT_GOLD
        );

        DrawRectangleRounded(
            Rectangle{
                center.x - 9,
                center.y - 4,
                18, 16
            },
            0.2f, 4,
            Theme::ACCENT_GOLD
        );

        DrawCircleV(
            Vector2{center.x, center.y + 3},
            2,
            Theme::BACKGROUND
        );
    }

    FontManager::DrawCentered(
        exitUnlocked ? "PASSAGE OPEN" : "LOCKED",
        center.x,
        y + 47,
        14,
        exitUnlocked
            ? Theme::SUCCESS
            : Theme::GOLD_LIGHT
    );
}

void Dungeon::Draw(float elapsedTime) const
{
    for (const Obstacle& obstacle : obstacles)
    {
        DrawObstacle(obstacle);
    }

    DrawExit(elapsedTime);
}


// Level 3 - The Forsaken Prison
void Dungeon::BuildLevelThree()
{
    spawnPosition = {640, 560};
    exitBounds = {590, 130, 100, 30};

    AddObstacle(260, 210, 40, 230, ObstacleType::WALL);
    AddObstacle(300, 210, 180, 40, ObstacleType::WALL);

    AddObstacle(500, 360, 40, 180, ObstacleType::WALL);

    AddObstacle(740, 210, 40, 230, ObstacleType::WALL);
    AddObstacle(780, 210, 180, 40, ObstacleType::WALL);

    AddObstacle(980, 360, 40, 180, ObstacleType::WALL);

    AddObstacle(130, 180, 44, 44, ObstacleType::CRATE);
    AddObstacle(1100, 490, 44, 44, ObstacleType::CRATE);

    AddObstacle(150, 480, 38, 44, ObstacleType::BARREL);
    AddObstacle(1100, 190, 38, 44, ObstacleType::BARREL);
}

// Level 4 - The Venomous Caverns
void Dungeon::BuildLevelFour()
{
    spawnPosition = {640, 560};
    exitBounds = {590, 130, 100, 30};

    AddObstacle(220, 230, 140, 55, ObstacleType::WALL);
    AddObstacle(450, 340, 100, 60, ObstacleType::WALL);

    AddObstacle(730, 230, 100, 60, ObstacleType::WALL);
    AddObstacle(920, 420, 150, 55, ObstacleType::WALL);

    AddObstacle(300, 470, 65, 65, ObstacleType::PILLAR);
    AddObstacle(920, 190, 65, 65, ObstacleType::PILLAR);

    AddObstacle(130, 360, 44, 44, ObstacleType::CRATE);
    AddObstacle(1100, 300, 38, 44, ObstacleType::BARREL);
}

// Level 5 - The Frozen Catacombs
void Dungeon::BuildLevelFive()
{
    spawnPosition = {640, 560};
    exitBounds = {590, 130, 100, 30};

    AddObstacle(250, 230, 180, 40, ObstacleType::WALL);
    AddObstacle(850, 230, 180, 40, ObstacleType::WALL);

    AddObstacle(250, 450, 180, 40, ObstacleType::WALL);
    AddObstacle(850, 450, 180, 40, ObstacleType::WALL);

    AddObstacle(480, 300, 60, 60, ObstacleType::PILLAR);
    AddObstacle(740, 300, 60, 60, ObstacleType::PILLAR);

    AddObstacle(140, 350, 44, 44, ObstacleType::CRATE);
    AddObstacle(1090, 350, 44, 44, ObstacleType::CRATE);
}

// Level 6 - The Shadow Labyrinth
void Dungeon::BuildLevelSix()
{
    spawnPosition = {140, 550};
    exitBounds = {1090, 130, 100, 30};

    AddObstacle(220, 130, 40, 310, ObstacleType::WALL);
    AddObstacle(420, 310, 40, 320, ObstacleType::WALL);

    AddObstacle(620, 130, 40, 280, ObstacleType::WALL);
    AddObstacle(820, 310, 40, 320, ObstacleType::WALL);

    AddObstacle(1020, 130, 40, 280, ObstacleType::WALL);

    AddObstacle(320, 200, 48, 48, ObstacleType::PILLAR);
    AddObstacle(720, 210, 48, 48, ObstacleType::PILLAR);

    AddObstacle(1110, 530, 38, 44, ObstacleType::BARREL);
}

// Level 8 - The Fallen King's Throne
void Dungeon::BuildLevelEight()
{
    spawnPosition = {640, 560};
    exitBounds = {590, 130, 100, 30};

    AddObstacle(260, 250, 60, 60, ObstacleType::PILLAR);
    AddObstacle(960, 250, 60, 60, ObstacleType::PILLAR);

    AddObstacle(260, 450, 60, 60, ObstacleType::PILLAR);
    AddObstacle(960, 450, 60, 60, ObstacleType::PILLAR);

    AddObstacle(430, 200, 70, 40, ObstacleType::WALL);
    AddObstacle(780, 200, 70, 40, ObstacleType::WALL);
}
