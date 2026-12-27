#include "LevelSelector.h"
#include "FontManager.h"
#include "Theme.h"
#include "Config.h"

namespace
{
    Rectangle GetButton(int level)
    {
        return Rectangle{
            750.0f + (level - 1) * 112.0f,
            664.0f,
            104.0f,
            38.0f
        };
    }

    bool IsHovered(Rectangle bounds)
    {
        return CheckCollisionPointRec(
            GetMousePosition(),
            bounds
        );
    }
}

namespace LevelSelector
{
    int Update(int currentLevel)
    {
        for (int level = 1;
             level <= Config::TOTAL_LEVELS;
             ++level)
        {
            if (IsHovered(GetButton(level)) &&
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                return level;
            }
        }

        return currentLevel;
    }

    void Draw(int currentLevel)
    {
        FontManager::Draw(
            "SELECT LEVEL",
            610, 675, 15,
            Theme::TEXT_SECONDARY
        );

        for (int level = 1;
             level <= Config::TOTAL_LEVELS;
             ++level)
        {
            Rectangle bounds = GetButton(level);

            bool active = level == currentLevel;
            bool hovered = IsHovered(bounds);

            Color background = active
                ? Color{76, 58, 34, 255}
                : Color{25, 28, 36, 255};

            if (hovered && !active)
            {
                background = Color{45, 42, 38, 255};
            }

            Color border = active || hovered
                ? Theme::ACCENT_GOLD
                : Theme::GOLD_DARK;

            DrawRectangleRec(
                Rectangle{
                    bounds.x + 2,
                    bounds.y + 3,
                    bounds.width,
                    bounds.height
                },
                Fade(BLACK, 0.45f)
            );

            DrawRectangleRec(bounds, background);

            DrawRectangleLinesEx(
                bounds,
                active ? 2.0f : 1.0f,
                border
            );

            FontManager::DrawCentered(
                TextFormat("Level %02d", level),
                bounds.x + bounds.width / 2.0f,
                bounds.y + 9,
                17,
                active
                    ? Theme::GOLD_LIGHT
                    : Theme::TEXT_PRIMARY
            );
        }
    }
}
