#include "UI.h"
#include "Theme.h"
#include "FontManager.h"

namespace UI
{
    void DrawCenteredText(
        const char* text,
        float centerX,
        float y,
        int fontSize,
        Color color)
    {
        FontManager::DrawCentered(
            text,
            centerX,
            y,
            static_cast<float>(fontSize),
            color
        );
    }

    void DrawHeading(
        const char* text,
        float centerX,
        float y,
        float fontSize,
        Color color)
    {
        FontManager::DrawCentered(
            text,
            centerX,
            y + 3.0f,
            fontSize,
            Fade(BLACK, 0.75f),
            true
        );

        FontManager::DrawCentered(
            text,
            centerX,
            y,
            fontSize,
            color,
            true
        );
    }

    void DrawDecorativeLine(
        float centerX,
        float y,
        float width)
    {
        float left = centerX - width / 2.0f;
        float right = centerX + width / 2.0f;

        DrawLineEx(
            Vector2{left, y},
            Vector2{centerX - 12, y},
            1.5f,
            Theme::GOLD_DARK
        );

        DrawLineEx(
            Vector2{centerX + 12, y},
            Vector2{right, y},
            1.5f,
            Theme::GOLD_DARK
        );

        DrawPoly(
            Vector2{centerX, y},
            4,
            7.0f,
            0.0f,
            Theme::ACCENT_GOLD
        );
    }

    void DrawPanel(
        Rectangle bounds,
        float opacity)
    {
        Rectangle shadow = {
            bounds.x + 5,
            bounds.y + 7,
            bounds.width,
            bounds.height
        };

        DrawRectangleRec(
            shadow,
            Fade(BLACK, 0.4f * opacity)
        );

        DrawRectangleRec(
            bounds,
            Fade(Theme::PANEL, opacity)
        );

        DrawRectangleLinesEx(
            bounds,
            2.0f,
            Fade(Theme::GOLD_DARK, opacity)
        );

        Rectangle inner = {
            bounds.x + 5,
            bounds.y + 5,
            bounds.width - 10,
            bounds.height - 10
        };

        DrawRectangleLinesEx(
            inner,
            1.0f,
            Fade(
                Theme::GOLD_DARK,
                opacity * 0.35f
            )
        );
    }

    bool Button(
        Rectangle bounds,
        const char* label,
        bool selected)
    {
        bool hovered = CheckCollisionPointRec(
            GetMousePosition(),
            bounds
        );

        bool active = selected;

        Color topColor = active
            ? Color{83, 65, 39, 255}
            : Color{35, 37, 45, 255};

        Color bottomColor = active
            ? Color{43, 34, 25, 255}
            : Color{19, 21, 28, 255};

        Color borderColor = active
            ? Theme::ACCENT_GOLD
            : Theme::GOLD_DARK;

        Color textColor = active
            ? Theme::GOLD_LIGHT
            : Theme::TEXT_PRIMARY;

        Rectangle shadow = {
            bounds.x + 3,
            bounds.y + 4,
            bounds.width,
            bounds.height
        };

        DrawRectangleRec(
            shadow,
            Fade(BLACK, 0.5f)
        );

        DrawRectangleGradientV(
            static_cast<int>(bounds.x),
            static_cast<int>(bounds.y),
            static_cast<int>(bounds.width),
            static_cast<int>(bounds.height),
            topColor,
            bottomColor
        );

        DrawRectangleLinesEx(
            bounds,
            active ? 2.0f : 1.0f,
            borderColor
        );

        Rectangle inner = {
            bounds.x + 4,
            bounds.y + 4,
            bounds.width - 8,
            bounds.height - 8
        };

        DrawRectangleLinesEx(
            inner,
            1.0f,
            Fade(borderColor, 0.25f)
        );

        if (active)
        {
            DrawPoly(
                Vector2{
                    bounds.x + 18,
                    bounds.y + bounds.height / 2
                },
                4,
                5.0f,
                0.0f,
                Theme::ACCENT_GOLD
            );

            DrawPoly(
                Vector2{
                    bounds.x + bounds.width - 18,
                    bounds.y + bounds.height / 2
                },
                4,
                5.0f,
                0.0f,
                Theme::ACCENT_GOLD
            );
        }

        constexpr float fontSize = 24.0f;
        constexpr float spacing = 1.0f;

        Font font = FontManager::Bold();

        Vector2 textSize = MeasureTextEx(
            font,
            label,
            fontSize,
            spacing
        );

        DrawTextEx(
            font,
            label,
            Vector2{
                bounds.x +
                    (bounds.width - textSize.x) / 2,
                bounds.y +
                    (bounds.height - textSize.y) / 2
            },
            fontSize,
            spacing,
            textColor
        );

        return hovered &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    }
}
