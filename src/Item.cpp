#include "Item.h"
#include "Theme.h"

#include <algorithm>
#include <cmath>

Item::Item(
    ItemType itemType,
    Vector2 spawnPosition,
    int itemValue)
    : type(itemType),
      position(spawnPosition),
      value(std::max(0, itemValue)),
      collected(false),
      animationTime(0.0f)
{
}

void Item::Update(float deltaTime)
{
    animationTime += std::clamp(
        deltaTime, 0.0f, 0.05f
    );
}

void Item::Collect()
{
    collected = true;
}

bool Item::IsCollected() const
{
    return collected;
}

bool Item::IsNear(
    Vector2 playerPosition,
    float radius) const
{
    float dx = playerPosition.x - position.x;
    float dy = playerPosition.y - position.y;

    return dx * dx + dy * dy <= radius * radius;
}

ItemType Item::GetType() const
{
    return type;
}

Vector2 Item::GetPosition() const
{
    return position;
}

int Item::GetValue() const
{
    return value;
}

Rectangle Item::GetBounds() const
{
    if (type == ItemType::TREASURE_CHEST)
    {
        return Rectangle{
            position.x - 23,
            position.y - 17,
            46, 34
        };
    }

    return Rectangle{
        position.x - 14,
        position.y - 14,
        28, 28
    };
}

void Item::DrawPotion() const
{
    float x = position.x;

    float y = position.y +
        std::sin(animationTime * 3.0f) * 3.0f;

    DrawEllipse(
        static_cast<int>(position.x),
        static_cast<int>(position.y + 17),
        15, 5,
        Fade(BLACK, 0.45f)
    );

    DrawCircleGradient(
        Vector2{x, y},
        38,
        Fade(Color{220, 45, 65, 255}, 0.22f),
        BLANK
    );

    // Bottle outline.
    DrawCircleV(
        Vector2{x, y + 3},
        14,
        Color{75, 29, 38, 255}
    );

    // Glass and potion.
    DrawCircleV(
        Vector2{x, y + 3},
        11,
        Color{196, 46, 65, 255}
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y + 7),
        9, 6,
        Color{235, 72, 85, 255}
    );

    // Bottle neck.
    DrawRectangleRec(
        Rectangle{x - 5, y - 15, 10, 10},
        Color{165, 75, 85, 255}
    );

    // Cork.
    DrawRectangleRounded(
        Rectangle{x - 7, y - 20, 14, 7},
        0.2f, 4,
        Color{177, 128, 67, 255}
    );

    // Glass highlight.
    DrawEllipse(
        static_cast<int>(x - 6),
        static_cast<int>(y - 1),
        2, 5,
        Fade(WHITE, 0.65f)
    );

    // Healing symbol.
    DrawRectangleRec(
        Rectangle{x - 5, y + 2, 10, 3},
        Color{255, 220, 210, 255}
    );

    DrawRectangleRec(
        Rectangle{x - 1.5f, y - 1.5f, 3, 10},
        Color{255, 220, 210, 255}
    );
}

void Item::DrawCoin() const
{
    float x = position.x;

    float y = position.y +
        std::sin(animationTime * 3.0f) * 2.5f;

    float width = 3.0f +
        std::abs(
            std::cos(animationTime * 4.0f)
        ) * 9.0f;

    DrawEllipse(
        static_cast<int>(position.x),
        static_cast<int>(position.y + 13),
        12, 4,
        Fade(BLACK, 0.4f)
    );

    DrawCircleGradient(
        Vector2{x, y},
        30,
        Fade(Theme::ACCENT_GOLD, 0.18f),
        BLANK
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y),
        width, 12,
        Theme::GOLD_DARK
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y),
        std::max(1.0f, width - 2),
        10,
        Theme::ACCENT_GOLD
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y),
        std::max(1.0f, width - 5),
        7,
        Theme::GOLD_LIGHT
    );
}

void Item::DrawKey() const
{
    float x = position.x;

    float y = position.y +
        std::sin(animationTime * 3.0f) * 4.0f;

    float glow = 0.22f +
        std::sin(animationTime * 4.0f) * 0.08f;

    DrawCircleGradient(
        Vector2{x, y},
        45,
        Fade(Theme::ACCENT_GOLD, glow),
        BLANK
    );

    // Key handle.
    DrawCircleV(
        Vector2{x - 9, y},
        10,
        Theme::GOLD_DARK
    );

    DrawCircleV(
        Vector2{x - 9, y},
        8,
        Theme::ACCENT_GOLD
    );

    DrawCircleV(
        Vector2{x - 9, y},
        4,
        Theme::BACKGROUND
    );

    // Key shaft.
    DrawRectangleRec(
        Rectangle{x - 1, y - 3, 23, 6},
        Theme::ACCENT_GOLD
    );

    // Key teeth.
    DrawRectangleRec(
        Rectangle{x + 12, y, 5, 9},
        Theme::ACCENT_GOLD
    );

    DrawRectangleRec(
        Rectangle{x + 19, y, 4, 7},
        Theme::ACCENT_GOLD
    );

    DrawLineEx(
        Vector2{x, y - 2},
        Vector2{x + 20, y - 2},
        1.5f,
        Theme::GOLD_LIGHT
    );

    // Magical sparkles.
    for (int i = 0; i < 4; ++i)
    {
        float angle =
            animationTime * 1.5f + i * 1.57f;

        Vector2 sparkle{
            x + std::cos(angle) * 25,
            y + std::sin(angle) * 18
        };

        DrawPoly(
            sparkle,
            4, 2.5f, 0,
            Fade(Theme::GOLD_LIGHT, 0.7f)
        );
    }
}

void Item::DrawChest() const
{
    float x = position.x;
    float y = position.y;

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y + 18),
        27, 8,
        Fade(BLACK, 0.5f)
    );

    if (!collected)
    {
        DrawCircleGradient(
            position,
            45,
            Fade(Theme::ACCENT_GOLD, 0.12f),
            BLANK
        );
    }

    // Wooden chest body.
    DrawRectangleRounded(
        Rectangle{x - 23, y - 5, 46, 23},
        0.15f, 4,
        Color{103, 62, 33, 255}
    );

    DrawRectangleLinesEx(
        Rectangle{x - 23, y - 5, 46, 23},
        2,
        Color{54, 34, 24, 255}
    );

    if (collected)
    {
        // Open lid.
        DrawRectangleRec(
            Rectangle{x - 23, y - 23, 46, 16},
            Color{78, 48, 29, 255}
        );

        DrawRectangleRec(
            Rectangle{x - 19, y - 20, 38, 10},
            Color{32, 24, 20, 255}
        );

        // Empty chest interior.
        DrawRectangleRec(
            Rectangle{x - 19, y - 5, 38, 8},
            Color{26, 20, 17, 255}
        );
    }
    else
    {
        // Closed curved lid.
        DrawRectangleRounded(
            Rectangle{x - 23, y - 17, 46, 18},
            0.4f, 6,
            Color{153, 100, 49, 255}
        );
    }

    // Metal reinforcement bands.
    for (int i = -1; i <= 1; i += 2)
    {
        DrawRectangleRec(
            Rectangle{
                x + i * 15.0f - 3,
                y - 5,
                6, 23
            },
            Theme::GOLD_DARK
        );

        if (!collected)
        {
            DrawRectangleRec(
                Rectangle{
                    x + i * 15.0f - 3,
                    y - 15,
                    6, 12
                },
                Theme::ACCENT_GOLD
            );
        }
    }

    // Golden lock.
    if (!collected)
    {
        DrawRectangleRounded(
            Rectangle{x - 6, y - 5, 12, 12},
            0.2f, 4,
            Theme::ACCENT_GOLD
        );

        DrawCircleV(
            Vector2{x, y},
            2,
            Theme::BACKGROUND
        );
    }
}

void Item::Draw() const
{
    // Open chests remain visible.
    // Other collected items disappear.
    if (collected &&
        type != ItemType::TREASURE_CHEST)
    {
        return;
    }

    switch (type)
    {
        case ItemType::HEALTH_POTION:
            DrawPotion();
            break;

        case ItemType::COIN:
            DrawCoin();
            break;

        case ItemType::DUNGEON_KEY:
            DrawKey();
            break;

        case ItemType::TREASURE_CHEST:
            DrawChest();
            break;
    }
}
