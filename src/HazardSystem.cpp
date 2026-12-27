#include "HazardSystem.h"
#include "Dungeon.h"
#include "Player.h"
#include "Config.h"
#include "Theme.h"

#include <algorithm>
#include <cmath>

namespace
{
    constexpr float FIRE_CYCLE = 4.0f;
    constexpr float FIRE_WARNING = 1.0f;
    constexpr float FIRE_DURATION = 1.5f;
}

HazardSystem::HazardSystem()
    : currentLevel(1),
      elapsedTime(0),
      poisonTimer(0),
      fireTimer(0),
      poisoned(false),
      burning(false)
{
}

void HazardSystem::Add(
    HazardType type,
    Rectangle bounds,
    float offset)
{
    hazards.push_back(
        Hazard{type, bounds, offset}
    );
}

void HazardSystem::Reset(
    const Dungeon& dungeon)
{
    hazards.clear();

    currentLevel = dungeon.GetLevel();

    elapsedTime = 0;
    poisonTimer = 0;
    fireTimer = 0;

    poisoned = false;
    burning = false;

    switch (currentLevel)
    {
        case 4:
            Add(
                HazardType::POISON,
                Rectangle{270, 320, 130, 85}
            );

            Add(
                HazardType::POISON,
                Rectangle{590, 260, 110, 105}
            );

            Add(
                HazardType::POISON,
                Rectangle{850, 310, 130, 75}
            );
            break;

        case 5:
            Add(
                HazardType::ICE,
                Rectangle{220, 300, 210, 120}
            );

            Add(
                HazardType::ICE,
                Rectangle{570, 270, 140, 220}
            );

            Add(
                HazardType::ICE,
                Rectangle{850, 300, 210, 120}
            );
            break;

        case 7:
            Add(
                HazardType::FIRE,
                Rectangle{550, 270, 180, 65},
                0.0f
            );

            Add(
                HazardType::FIRE,
                Rectangle{550, 430, 180, 65},
                2.0f
            );

            Add(
                HazardType::FIRE,
                Rectangle{200, 310, 105, 110},
                1.0f
            );

            Add(
                HazardType::FIRE,
                Rectangle{975, 310, 105, 110},
                3.0f
            );
            break;

        default:
            break;
    }
}

float HazardSystem::FirePhase(
    const Hazard& hazard) const
{
    return std::fmod(
        elapsedTime + hazard.phaseOffset,
        FIRE_CYCLE
    );
}

bool HazardSystem::IsOnIce(
    Vector2 position) const
{
    for (const Hazard& hazard : hazards)
    {
        if (hazard.type == HazardType::ICE &&
            CheckCollisionPointRec(
                position,
                hazard.bounds))
        {
            return true;
        }
    }

    return false;
}

void HazardSystem::Update(
    float deltaTime,
    Player& player)
{
    deltaTime = std::clamp(
        deltaTime, 0.0f, 0.05f
    );

    elapsedTime += deltaTime;

    poisoned = false;
    burning = false;

    if (!player.IsAlive())
        return;

    Vector2 position = player.GetPosition();

    for (const Hazard& hazard : hazards)
    {
        if (!CheckCollisionPointRec(
                position,
                hazard.bounds))
        {
            continue;
        }

        if (hazard.type == HazardType::POISON)
        {
            poisoned = true;
        }

        if (hazard.type == HazardType::FIRE)
        {
            float phase = FirePhase(hazard);

            if (phase >= FIRE_WARNING &&
                phase < FIRE_WARNING + FIRE_DURATION)
            {
                burning = true;
            }
        }
    }

    if (poisoned)
    {
        poisonTimer += deltaTime;

        if (poisonTimer >= 1.0f)
        {
            player.TakeDamage(5);
            poisonTimer = 0.0f;
        }
    }
    else
    {
        poisonTimer = 0.0f;
    }

    fireTimer = std::max(
        0.0f,
        fireTimer - deltaTime
    );

    if (burning && fireTimer <= 0.0f)
    {
        player.TakeDamage(15);
        fireTimer = 1.0f;
    }
}

const char* HazardSystem::GetWarning() const
{
    if (burning)
        return "FIRE DAMAGE - Move away!";

    if (poisoned)
        return "POISON - Leave the toxic pool!";

    return "";
}

void HazardSystem::DrawPoison(
    const Hazard& hazard) const
{
    Rectangle b = hazard.bounds;

    DrawRectangleRounded(
        b, 0.35f, 8,
        Color{42, 69, 26, 255}
    );

    Rectangle inner{
        b.x + 5,
        b.y + 5,
        b.width - 10,
        b.height - 10
    };

    DrawRectangleRounded(
        inner, 0.35f, 8,
        Color{79, 116, 38, 255}
    );

    Vector2 center{
        b.x + b.width / 2,
        b.y + b.height / 2
    };

    DrawCircleGradient(
        center,
        b.width * 0.65f,
        Fade(Color{140, 220, 50, 255}, 0.18f),
        BLANK
    );

    for (int i = 0; i < 12; ++i)
    {
        float x = center.x +
            std::sin(i * 2.31f) *
            (b.width / 2 - 14);

        float y = center.y +
            std::cos(i * 1.73f) *
            (b.height / 2 - 14);

        float radius =
            3.0f +
            std::sin(elapsedTime * 3 + i) * 2;

        DrawCircleV(
            Vector2{x, y},
            radius,
            Fade(
                Color{180, 230, 75, 255},
                0.65f
            )
        );

        DrawCircleV(
            Vector2{x - 1, y - 1},
            1,
            Fade(WHITE, 0.45f)
        );
    }
}

void HazardSystem::DrawIce(
    const Hazard& hazard) const
{
    Rectangle b = hazard.bounds;

    DrawRectangleRounded(
        b, 0.15f, 6,
        Color{58, 105, 135, 255}
    );

    DrawRectangleGradientV(
        static_cast<int>(b.x + 3),
        static_cast<int>(b.y + 3),
        static_cast<int>(b.width - 6),
        static_cast<int>(b.height - 6),
        Fade(Color{165, 225, 250, 255}, 0.6f),
        Fade(Color{70, 145, 185, 255}, 0.25f)
    );

    DrawRectangleLinesEx(
        b, 2,
        Fade(Color{170, 225, 255, 255}, 0.7f)
    );

    for (int i = 0; i < 6; ++i)
    {
        float x = b.x + 15 +
            i * (b.width - 30) / 6;

        float y = b.y + b.height / 2;

        DrawLineEx(
            Vector2{x, b.y + 5},
            Vector2{x + 8, y},
            1.5f,
            Fade(WHITE, 0.4f)
        );

        DrawLineEx(
            Vector2{x + 8, y},
            Vector2{x - 5, b.y + b.height - 5},
            1.5f,
            Fade(WHITE, 0.35f)
        );
    }

    for (int i = 0; i < 5; ++i)
    {
        float x = b.x + 15 +
            (std::sin(i * 4.1f) + 1) *
            (b.width - 30) / 2;

        float y = b.y + 15 +
            (std::cos(i * 2.3f) + 1) *
            (b.height - 30) / 2;

        float alpha =
            0.4f +
            std::sin(elapsedTime * 2 + i) * 0.25f;

        DrawPoly(
            Vector2{x, y},
            4, 3, 0,
            Fade(WHITE, alpha)
        );
    }
}

void HazardSystem::DrawFire(
    const Hazard& hazard) const
{
    Rectangle b = hazard.bounds;

    float phase = FirePhase(hazard);

    bool warning =
        phase < FIRE_WARNING;

    bool active =
        phase >= FIRE_WARNING &&
        phase < FIRE_WARNING + FIRE_DURATION;

    DrawRectangleRec(
        b,
        Color{48, 42, 43, 255}
    );

    DrawRectangleLinesEx(
        b, 2,
        active
            ? Color{255, 100, 35, 255}
            : Theme::GOLD_DARK
    );

    for (float x = b.x + 12;
         x < b.x + b.width - 5;
         x += 20)
    {
        DrawLineEx(
            Vector2{x, b.y + 5},
            Vector2{x, b.y + b.height - 5},
            4,
            Color{20, 19, 23, 255}
        );
    }

    if (warning)
    {
        float pulse =
            0.15f +
            std::sin(elapsedTime * 12) * 0.1f;

        DrawRectangleRec(
            b,
            Fade(ORANGE, pulse)
        );

        DrawRectangleLinesEx(
            b, 3,
            Fade(ORANGE, 0.85f)
        );
    }

    if (!active)
        return;

    DrawRectangleRec(
        b,
        Fade(RED, 0.15f)
    );

    Vector2 center{
        b.x + b.width / 2,
        b.y + b.height / 2
    };

    DrawCircleGradient(
        center,
        b.width * 0.75f,
        Fade(ORANGE, 0.3f),
        BLANK
    );

    for (float x = b.x + 15;
         x < b.x + b.width - 5;
         x += 25)
    {
        float y = center.y;

        float height =
            17 +
            std::sin(elapsedTime * 13 + x) * 6;

        DrawEllipse(
            static_cast<int>(x),
            static_cast<int>(y),
            10, height,
            Color{240, 75, 20, 255}
        );

        DrawEllipse(
            static_cast<int>(x),
            static_cast<int>(y + 4),
            5, height * 0.65f,
            Color{255, 218, 100, 255}
        );
    }
}

void HazardSystem::Draw() const
{
    for (const Hazard& hazard : hazards)
    {
        switch (hazard.type)
        {
            case HazardType::POISON:
                DrawPoison(hazard);
                break;

            case HazardType::ICE:
                DrawIce(hazard);
                break;

            case HazardType::FIRE:
                DrawFire(hazard);
                break;
        }
    }
}

void HazardSystem::DrawDarkness(
    Vector2 playerPosition) const
{
    if (currentLevel != 6)
        return;

    constexpr int CELL = 12;

    constexpr float CLEAR_RADIUS = 125.0f;
    constexpr float FADE_RADIUS = 245.0f;

    BeginScissorMode(60, 130, 1160, 500);

    for (int y = 130; y < 630; y += CELL)
    {
        for (int x = 60; x < 1220; x += CELL)
        {
            float dx =
                x + CELL / 2.0f - playerPosition.x;

            float dy =
                y + CELL / 2.0f - playerPosition.y;

            float distance =
                std::sqrt(dx * dx + dy * dy);

            float opacity = std::clamp(
                (distance - CLEAR_RADIUS) /
                (FADE_RADIUS - CLEAR_RADIUS),
                0.0f,
                1.0f
            );

            if (opacity > 0.0f)
            {
                DrawRectangle(
                    x, y, CELL, CELL,
                    Fade(
                        Color{5, 4, 10, 255},
                        opacity * 0.92f
                    )
                );
            }
        }
    }

    EndScissorMode();
}
