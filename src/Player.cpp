#include "Player.h"
#include "Dungeon.h"
#include "Config.h"
#include "Theme.h"

#include <algorithm>
#include <cmath>

namespace
{
    constexpr float ATTACK_DURATION = 0.22f;
    constexpr float ATTACK_COOLDOWN = 0.42f;

    constexpr Color ARMOR = {155, 166, 181, 255};
    constexpr Color ARMOR_LIGHT = {218, 225, 233, 255};
    constexpr Color ARMOR_DARK = {76, 87, 105, 255};
    constexpr Color CAPE = {35, 65, 105, 255};
    constexpr Color CAPE_LIGHT = {52, 91, 142, 255};
    constexpr Color LEATHER = {79, 49, 32, 255};
}

Player::Player()
    : position{640.0f, 560.0f},
      direction(Direction::DOWN),
      speed(Config::PLAYER_SPEED),
      animationTime(0.0f),
      attackTimer(0.0f),
      attackCooldown(0.0f),
      damageFlashTimer(0.0f),
      health(Config::PLAYER_MAX_HEALTH),
      maxHealth(Config::PLAYER_MAX_HEALTH),
      moving(false)
{
}

void Player::Reset(Vector2 spawnPosition)
{
    position = spawnPosition;
    direction = Direction::DOWN;

    health = maxHealth;

    animationTime = 0.0f;
    attackTimer = 0.0f;
    attackCooldown = 0.0f;
    damageFlashTimer = 0.0f;

    moving = false;
}

void Player::Update(
    float deltaTime,
    const Dungeon& dungeon)
{
    if (!IsAlive())
    {
        return;
    }

    deltaTime = std::clamp(
        deltaTime, 0.0f, 0.05f
    );

    damageFlashTimer = std::max(
        0.0f,
        damageFlashTimer - deltaTime
    );

    UpdateMovement(deltaTime, dungeon);
    UpdateAttack(deltaTime);

    animationTime += deltaTime;
}

void Player::UpdateMovement(
    float deltaTime,
    const Dungeon& dungeon)
{
    Vector2 movement{0.0f, 0.0f};

    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
        movement.y -= 1.0f;

    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        movement.y += 1.0f;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        movement.x -= 1.0f;

    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        movement.x += 1.0f;

    float length = std::sqrt(
        movement.x * movement.x +
        movement.y * movement.y
    );

    moving = false;

    if (length <= 0.0f)
    {
        return;
    }

    movement.x /= length;
    movement.y /= length;

    if (!IsAttacking())
    {
        if (std::abs(movement.x) >
            std::abs(movement.y))
        {
            direction = movement.x > 0
                ? Direction::RIGHT
                : Direction::LEFT;
        }
        else
        {
            direction = movement.y > 0
                ? Direction::DOWN
                : Direction::UP;
        }
    }

    float movementSpeed = IsAttacking()
        ? speed * 0.55f
        : speed;

    Rectangle arena = dungeon.GetArena();

    Vector2 originalPosition = position;

    // Resolve horizontal movement independently.
    float oldX = position.x;

    position.x +=
        movement.x * movementSpeed * deltaTime;

    position.x = std::clamp(
        position.x,
        arena.x + 26.0f,
        arena.x + arena.width - 26.0f
    );

    if (dungeon.Collides(GetBounds()))
    {
        position.x = oldX;
    }

    // Resolve vertical movement independently.
    float oldY = position.y;

    position.y +=
        movement.y * movementSpeed * deltaTime;

    position.y = std::clamp(
        position.y,
        arena.y + 38.0f,
        arena.y + arena.height - 34.0f
    );

    if (dungeon.Collides(GetBounds()))
    {
        position.y = oldY;
    }

    moving =
        std::abs(position.x - originalPosition.x) > 0.01f ||
        std::abs(position.y - originalPosition.y) > 0.01f;
}

void Player::UpdateAttack(float deltaTime)
{
    attackTimer = std::max(
        0.0f, attackTimer - deltaTime
    );

    attackCooldown = std::max(
        0.0f, attackCooldown - deltaTime
    );

    if (IsKeyPressed(KEY_SPACE) &&
        attackCooldown <= 0.0f)
    {
        attackTimer = ATTACK_DURATION;
        attackCooldown = ATTACK_COOLDOWN;
    }
}

void Player::TakeDamage(int amount)
{
    if (amount <= 0 || !IsAlive())
        return;

    health = std::max(0, health - amount);
    damageFlashTimer = 0.18f;
}

void Player::Heal(int amount)
{
    if (amount <= 0 || !IsAlive())
        return;

    health += std::min(amount, maxHealth - health);
}

Vector2 Player::GetPosition() const
{
    return position;
}

Rectangle Player::GetBounds() const
{
    return Rectangle{
        position.x - 20,
        position.y - 32,
        40,
        60
    };
}

Rectangle Player::GetAttackBounds() const
{
    switch (direction)
    {
        case Direction::UP:
            return Rectangle{
                position.x - 30,
                position.y - 75,
                60, 65
            };

        case Direction::DOWN:
            return Rectangle{
                position.x - 30,
                position.y + 5,
                60, 65
            };

        case Direction::LEFT:
            return Rectangle{
                position.x - 75,
                position.y - 30,
                65, 60
            };

        case Direction::RIGHT:
            return Rectangle{
                position.x + 10,
                position.y - 30,
                65, 60
            };
    }

    return Rectangle{};
}

int Player::GetHealth() const
{
    return health;
}

int Player::GetMaxHealth() const
{
    return maxHealth;
}

bool Player::IsAlive() const
{
    return health > 0;
}

bool Player::IsAttacking() const
{
    return attackTimer > 0.0f;
}

void Player::DrawShadow() const
{
    DrawEllipse(
        static_cast<int>(position.x),
        static_cast<int>(position.y + 19),
        24, 10,
        Fade(BLACK, 0.55f)
    );
}

void Player::DrawCharacter() const
{
    float bob = moving
        ? std::sin(animationTime * 13.0f) * 2.0f
        : std::sin(animationTime * 3.0f) * 0.8f;

    float x = position.x;
    float y = position.y + bob;

    float stride = moving
        ? std::sin(animationTime * 13.0f) * 5.0f
        : 0.0f;

    Color armorColor = damageFlashTimer > 0
        ? Theme::DANGER
        : ARMOR;

    DrawRectangleRounded(
        Rectangle{x - 18, y - 6, 36, 34},
        0.35f, 6, CAPE
    );

    DrawRectangleRec(
        Rectangle{x - 12, y + 2, 5, 22},
        CAPE_LIGHT
    );

    DrawRectangleRounded(
        Rectangle{x - 13, y + 13 + stride, 10, 14},
        0.2f, 4, ARMOR_DARK
    );

    DrawRectangleRounded(
        Rectangle{x + 3, y + 13 - stride, 10, 14},
        0.2f, 4, ARMOR_DARK
    );

    DrawRectangleRounded(
        Rectangle{x - 15, y - 12, 30, 31},
        0.25f, 6, armorColor
    );

    DrawRectangleRounded(
        Rectangle{x - 10, y - 8, 20, 19},
        0.2f, 4, ARMOR_LIGHT
    );

    DrawCircleV(
        Vector2{x - 17, y - 6},
        9, ARMOR_DARK
    );

    DrawCircleV(
        Vector2{x + 17, y - 6},
        9, ARMOR_DARK
    );

    DrawCircleV(
        Vector2{x - 18, y - 8},
        7, armorColor
    );

    DrawCircleV(
        Vector2{x + 18, y - 8},
        7, armorColor
    );

    DrawRectangleRec(
        Rectangle{x - 15, y + 10, 30, 5},
        LEATHER
    );

    DrawRectangleRec(
        Rectangle{x - 4, y + 9, 8, 7},
        Theme::ACCENT_GOLD
    );

    DrawRectangleRounded(
        Rectangle{x - 15, y - 36, 30, 29},
        0.45f, 8, ARMOR_DARK
    );

    DrawRectangleRounded(
        Rectangle{x - 13, y - 35, 26, 25},
        0.4f, 8, armorColor
    );

    DrawRectangleRounded(
        Rectangle{x - 9, y - 33, 8, 19},
        0.3f, 4, ARMOR_LIGHT
    );

    switch (direction)
    {
        case Direction::DOWN:
            DrawRectangleRec(
                Rectangle{x - 11, y - 24, 22, 6},
                Theme::BACKGROUND
            );

            DrawRectangleRec(
                Rectangle{x - 2, y - 24, 4, 12},
                ARMOR_DARK
            );
            break;

        case Direction::LEFT:
            DrawRectangleRec(
                Rectangle{x - 13, y - 24, 12, 6},
                Theme::BACKGROUND
            );
            break;

        case Direction::RIGHT:
            DrawRectangleRec(
                Rectangle{x + 1, y - 24, 12, 6},
                Theme::BACKGROUND
            );
            break;

        case Direction::UP:
            DrawRectangleRec(
                Rectangle{x - 2, y - 32, 4, 20},
                ARMOR_DARK
            );
            break;
    }

    DrawPoly(
        Vector2{x, y + 1},
        4, 4, 0,
        Theme::ACCENT_GOLD
    );
}

void Player::DrawSword() const
{
    float angle = 0.0f;

    switch (direction)
    {
        case Direction::RIGHT: angle = 0; break;
        case Direction::DOWN: angle = 90; break;
        case Direction::LEFT: angle = 180; break;
        case Direction::UP: angle = 270; break;
    }

    if (IsAttacking())
    {
        float progress =
            1.0f - attackTimer / ATTACK_DURATION;

        angle += -65.0f + progress * 130.0f;
    }
    else
    {
        angle += 30.0f;
    }

    float radians = angle * 0.0174532925f;

    Vector2 forward{
        std::cos(radians),
        std::sin(radians)
    };

    Vector2 perpendicular{
        -forward.y,
        forward.x
    };

    Vector2 hand{
        position.x + forward.x * 20,
        position.y + forward.y * 20
    };

    Vector2 tip{
        hand.x + forward.x * 38,
        hand.y + forward.y * 38
    };

    DrawLineEx(hand, tip, 8, ARMOR_DARK);
    DrawLineEx(hand, tip, 5, ARMOR_LIGHT);

    DrawLineEx(
        Vector2{
            hand.x + perpendicular.x * 1.5f,
            hand.y + perpendicular.y * 1.5f
        },
        Vector2{
            tip.x + perpendicular.x * 1.5f,
            tip.y + perpendicular.y * 1.5f
        },
        1.5f, WHITE
    );

    DrawLineEx(
        Vector2{
            hand.x - perpendicular.x * 9,
            hand.y - perpendicular.y * 9
        },
        Vector2{
            hand.x + perpendicular.x * 9,
            hand.y + perpendicular.y * 9
        },
        5, Theme::ACCENT_GOLD
    );

    DrawLineEx(
        hand,
        Vector2{
            hand.x - forward.x * 10,
            hand.y - forward.y * 10
        },
        5, LEATHER
    );
}

void Player::DrawAttackEffect() const
{
    if (!IsAttacking())
        return;

    float angle = 0.0f;

    switch (direction)
    {
        case Direction::RIGHT: angle = 0; break;
        case Direction::DOWN: angle = 90; break;
        case Direction::LEFT: angle = 180; break;
        case Direction::UP: angle = 270; break;
    }

    float opacity = attackTimer / ATTACK_DURATION;

    DrawRing(
        position,
        42.0f, 68.0f,
        angle - 65.0f,
        angle + 65.0f,
        32,
        Fade(Theme::ACCENT_GOLD, opacity * 0.25f)
    );

    DrawRing(
        position,
        64.0f, 68.0f,
        angle - 65.0f,
        angle + 65.0f,
        32,
        Fade(Theme::GOLD_LIGHT, opacity * 0.9f)
    );
}

void Player::Draw() const
{
    DrawShadow();
    DrawAttackEffect();

    if (direction == Direction::UP)
    {
        DrawSword();
        DrawCharacter();
    }
    else
    {
        DrawCharacter();
        DrawSword();
    }
}
