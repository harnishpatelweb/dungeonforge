#include "LevelSelector.h"
#include "FontManager.h"
#include "Theme.h"
#include "Config.h"
#include "UI.h"
#include "raylib.h"

namespace
{
    bool open = false;

    const char* LevelName(int level)
    {
        switch (level)
        {
            case 1:
                return "The Forgotten Dungeon";

            case 2:
                return "The Hollow Crypt";

            case 3:
                return Config::TOTAL_LEVELS == 3
                    ? "The Infernal Sanctum"
                    : "The Forsaken Prison";

            case 4:
                return "The Venomous Caverns";

            case 5:
                return "The Frozen Catacombs";

            case 6:
                return "The Shadow Labyrinth";

            case 7:
                return "The Infernal Sanctum";

            case 8:
                return "The Fallen King's Throne";

            default:
                return "Unknown Chamber";
        }
    }

    Rectangle SelectorButton()
    {
        return Rectangle{920, 664, 290, 38};
    }

    Rectangle CloseButton()
    {
        return Rectangle{510, 600, 260, 45};
    }

    Rectangle LevelCard(int level)
    {
        int index = level - 1;

        int column = index % 2;
        int row = index / 2;

        return Rectangle{
            240.0f + column * 410.0f,
            185.0f + row * 98.0f,
            390.0f,
            86.0f
        };
    }

    bool Hovered(Rectangle bounds)
    {
        return CheckCollisionPointRec(
            GetMousePosition(),
            bounds
        );
    }

    bool Clicked(Rectangle bounds)
    {
        return Hovered(bounds) &&
               IsMouseButtonPressed(
                   MOUSE_BUTTON_LEFT
               );
    }

    void DrawLock(Vector2 position)
    {
        DrawRing(
            Vector2{
                position.x,
                position.y - 5
            },
            5, 8,
            0, 360, 20,
            Theme::TEXT_MUTED
        );

        DrawRectangleRounded(
            Rectangle{
                position.x - 10,
                position.y - 2,
                20, 16
            },
            0.2f, 4,
            Theme::TEXT_MUTED
        );

        DrawCircleV(
            Vector2{
                position.x,
                position.y + 5
            },
            2,
            Theme::BACKGROUND
        );
    }
}

namespace LevelSelector
{
    void Reset()
    {
        open = false;
    }

    bool IsOpen()
    {
        return open;
    }

    int Update(
        int currentLevel,
        int highestUnlocked,
        int highestCompleted)
    {
        (void)highestCompleted;

        if (!open)
        {
            if (Clicked(SelectorButton()))
                open = true;

            return currentLevel;
        }

        if (Clicked(CloseButton()))
        {
            open = false;
            return currentLevel;
        }

        for (int level = 1;
             level <= Config::TOTAL_LEVELS;
             ++level)
        {
            if (level > highestUnlocked)
                continue;

            if (Clicked(LevelCard(level)))
            {
                open = false;
                return level;
            }
        }

        return currentLevel;
    }

    void Draw(
        int currentLevel,
        int highestUnlocked,
        int highestCompleted)
    {
        UI::Button(
            SelectorButton(),
            TextFormat(
                "Select Level  |  %02d / %02d",
                highestUnlocked,
                Config::TOTAL_LEVELS
            ),
            Hovered(SelectorButton())
        );

        if (!open)
            return;

        DrawRectangle(
            0, 0,
            Config::SCREEN_WIDTH,
            Config::SCREEN_HEIGHT,
            Fade(BLACK, 0.88f)
        );

        UI::DrawPanel(
            Rectangle{190, 35, 900, 650},
            0.98f
        );

        UI::DrawHeading(
            "SELECT CHAMBER",
            640, 65, 42,
            Theme::ACCENT_GOLD
        );

        FontManager::DrawCentered(
            "Conquer the dungeon. Unlock your path.",
            640, 125, 20,
            Theme::TEXT_SECONDARY
        );

        UI::DrawDecorativeLine(
            640, 160, 650
        );

        for (int level = 1;
             level <= Config::TOTAL_LEVELS;
             ++level)
        {
            Rectangle bounds = LevelCard(level);

            bool unlocked =
                level <= highestUnlocked;

            bool completed =
                level <= highestCompleted;

            bool active =
                level == currentLevel;

            bool hovered =
                unlocked && Hovered(bounds);

            Color background =
                Color{25, 29, 38, 255};

            if (active)
            {
                background =
                    Color{76, 58, 34, 255};
            }
            else if (hovered)
            {
                background =
                    Color{45, 42, 38, 255};
            }

            DrawRectangleRec(
                bounds,
                background
            );

            DrawRectangleLinesEx(
                bounds,
                active ? 2.0f : 1.0f,
                unlocked
                    ? Theme::GOLD_DARK
                    : Theme::TEXT_MUTED
            );

            Color titleColor = unlocked
                ? Theme::GOLD_LIGHT
                : Theme::TEXT_MUTED;

            FontManager::Draw(
                TextFormat("LEVEL %02d", level),
                bounds.x + 15,
                bounds.y + 9,
                16,
                titleColor
            );

            FontManager::Draw(
                LevelName(level),
                bounds.x + 15,
                bounds.y + 30,
                20,
                unlocked
                    ? Theme::TEXT_PRIMARY
                    : Theme::TEXT_MUTED
            );

            const char* status =
                !unlocked ? "LOCKED" :
                active ? "CURRENT CHAMBER" :
                completed ? "COMPLETED" :
                "AVAILABLE";

            FontManager::Draw(
                status,
                bounds.x + 15,
                bounds.y + 59,
                14,
                completed && !active
                    ? Theme::SUCCESS
                    : titleColor
            );

            if (!unlocked)
            {
                DrawLock(
                    Vector2{
                        bounds.x +
                            bounds.width - 27,
                        bounds.y + 20
                    }
                );
            }
            else if (completed)
            {
                Vector2 center{
                    bounds.x +
                        bounds.width - 27,
                    bounds.y + 20
                };

                DrawCircleV(
                    center, 10,
                    Theme::SUCCESS
                );

                DrawLineEx(
                    Vector2{
                        center.x - 5,
                        center.y
                    },
                    Vector2{
                        center.x - 1,
                        center.y + 4
                    },
                    2, WHITE
                );

                DrawLineEx(
                    Vector2{
                        center.x - 1,
                        center.y + 4
                    },
                    Vector2{
                        center.x + 6,
                        center.y - 4
                    },
                    2, WHITE
                );
            }
        }

        FontManager::DrawCentered(
            TextFormat(
                "%d / %d chambers unlocked",
                highestUnlocked,
                Config::TOTAL_LEVELS
            ),
            640, 575, 17,
            Theme::GOLD_LIGHT
        );

        UI::Button(
            CloseButton(),
            "Return to Dungeon",
            Hovered(CloseButton())
        );
    }
}
