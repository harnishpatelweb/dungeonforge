#include "InputManager.h"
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
    constexpr float INVULNERABILITY_DURATION = 0.8f;

    constexpr Color ARMOR = {155, 166, 181, 255};
    constexpr Color ARMOR_LIGHT = {218, 225, 233, 255};
    constexpr Color ARMOR_DARK = {76, 87, 105, 255};
    constexpr Color CAPE = {35, 65, 105, 255};
    constexpr Color CAPE_LIGHT = {52, 91, 142, 255};
    constexpr Color LEATHER = {79, 49, 32, 255};

    float DirectionAngle(Direction direction)
    {
        switch (direction)
        {
            case Direction::RIGHT: return 0;
            case Direction::DOWN: return 90;
            case Direction::LEFT: return 180;
            case Direction::UP: return 270;
        }

        return 0;
    }
}

Player::Player()
    : position{640, 560},
      direction(Direction::DOWN),
      speed(Config::PLAYER_SPEED),
      animationTime(0),
      attackTimer(0),
      attackCooldown(0),
      damageFlashTimer(0),
      invulnerabilityTimer(0),
      health(Config::PLAYER_MAX_HEALTH),
      maxHealth(Config::PLAYER_MAX_HEALTH),
      moving(false),
      attackId(0)
{
}

void Player::Reset(Vector2 spawnPosition)
{
    position = spawnPosition;
    iceVelocity = {0.0f, 0.0f};
    onIce = false;

    direction = Direction::DOWN;

    health = maxHealth;

    animationTime = 0;
    attackTimer = 0;
    attackCooldown = 0;
    damageFlashTimer = 0;
    invulnerabilityTimer = 0;

    moving = false;
    attackId = 0;
}

void Player::Update(
    float deltaTime,
    const Dungeon& dungeon)
{
    if (!IsAlive())
        return;

    deltaTime = std::clamp(
        deltaTime, 0.0f, 0.05f
    );

    damageFlashTimer = std::max(
        0.0f, damageFlashTimer - deltaTime
    );

    invulnerabilityTimer = std::max(
        0.0f, invulnerabilityTimer - deltaTime
    );

    UpdateMovement(deltaTime, dungeon);
    UpdateAttack(deltaTime);

    animationTime += deltaTime;
}

void Player::UpdateMovement(
    float deltaTime,
    const Dungeon& dungeon)
{
    Vector2 movement = InputManager::Movement();

    if (onIce)
    {
        float blend = std::clamp(
            deltaTime * 3.0f,
            0.0f,
            1.0f
        );

        iceVelocity.x +=
            (movement.x - iceVelocity.x) * blend;

        iceVelocity.y +=
            (movement.y - iceVelocity.y) * blend;

        movement = iceVelocity;
    }
    else
    {
        iceVelocity = movement;
    }

    float length = std::sqrt(
        movement.x * movement.x +
        movement.y * movement.y
    );

    moving = false;

    if (length <= 0.025f)
        return;

    if (!onIce || length > 1.0f)
    {
        movement.x /= length;
        movement.y /= length;
    }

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

    Vector2 original = position;

    position.x +=
        movement.x * movementSpeed * deltaTime;

    position.x = std::clamp(
        position.x,
        arena.x + 26,
        arena.x + arena.width - 26
    );

    if (dungeon.Collides(GetBounds()))
        position.x = original.x;

    position.y +=
        movement.y * movementSpeed * deltaTime;

    position.y = std::clamp(
        position.y,
        arena.y + 38,
        arena.y + arena.height - 34
    );

    if (dungeon.Collides(GetBounds()))
        position.y = original.y;

    moving =
        std::abs(position.x - original.x) > 0.01f ||
        std::abs(position.y - original.y) > 0.01f;
}

void Player::UpdateAttack(float deltaTime)
{
    attackTimer = std::max(
        0.0f, attackTimer - deltaTime
    );

    attackCooldown = std::max(
        0.0f, attackCooldown - deltaTime
    );

    if (InputManager::AttackPressed() &&
        attackCooldown <= 0)
    {
        attackTimer = ATTACK_DURATION;
        attackCooldown = ATTACK_COOLDOWN;

        ++attackId;
    }
}

void Player::TakeDamage(int amount)
{
    if (amount <= 0 ||
        !IsAlive() ||
        IsInvulnerable())
    {
        return;
    }

    int reducedDamage = std::max(
        1,
        static_cast<int>(
            std::round(
                amount *
                (1.0f - equipment.DamageReduction() / 100.0f)
            )
        )
    );

    health = std::max(
        0,
        health - reducedDamage
    );

    damageFlashTimer = 0.18f;
    invulnerabilityTimer = INVULNERABILITY_DURATION;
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
        40, 60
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
    return attackTimer > 0;
}

bool Player::IsInvulnerable() const
{
    return invulnerabilityTimer > 0;
}

std::uint64_t Player::GetAttackId() const
{
    return attackId;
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
        ? std::sin(animationTime * 13) * 2
        : std::sin(animationTime * 3) * 0.8f;

    float x = position.x;
    float y = position.y + bob;

    float stride = moving
        ? std::sin(animationTime * 13) * 5
        : 0;

    Color equippedArmor = ARMOR;

    if (equipment.armor == ArmorTier::REINFORCED)
    {
        equippedArmor =
            Color{115, 145, 185, 255};
    }
    else if (equipment.armor == ArmorTier::LEGENDARY)
    {
        equippedArmor =
            Color{205, 170, 95, 255};
    }

    Color armorColor = damageFlashTimer > 0
        ? Theme::DANGER
        : equippedArmor;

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
    float angle = DirectionAngle(direction);

    if (IsAttacking())
    {
        float progress =
            1.0f - attackTimer / ATTACK_DURATION;

        angle += -65 + progress * 130;
    }
    else
    {
        angle += 30;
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

    Color bladeColor = ARMOR_LIGHT;

    if (equipment.sword == SwordTier::STEEL)
    {
        bladeColor =
            Color{225, 240, 255, 255};
    }
    else if (equipment.sword == SwordTier::ENCHANTED)
    {
        bladeColor =
            Color{195, 145, 255, 255};

        DrawLineEx(
            hand, tip, 20,
            Fade(bladeColor, 0.12f)
        );

        DrawLineEx(
            hand, tip, 13,
            Fade(bladeColor, 0.25f)
        );

        DrawCircleGradient(
            tip, 22,
            Fade(bladeColor, 0.25f),
            BLANK
        );
    }

    DrawLineEx(hand, tip, 8, ARMOR_DARK);
    DrawLineEx(hand, tip, 5, bladeColor);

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

    float progress = std::clamp(
        1.0f - attackTimer / ATTACK_DURATION,
        0.0f, 1.0f
    );

    float opacity = std::clamp(
        attackTimer / ATTACK_DURATION,
        0.0f, 1.0f
    );

    float directionAngle =
        DirectionAngle(direction);

    float swingAngle =
        directionAngle - 65 +
        progress * 130;

    float trailStart = std::max(
        directionAngle - 65,
        swingAngle - 85
    );

    Color trail = Theme::ACCENT_GOLD;
    Color highlight = Theme::GOLD_LIGHT;

    if (equipment.sword == SwordTier::STEEL)
    {
        trail = Color{145, 184, 223, 255};
        highlight = Color{225, 240, 255, 255};
    }
    else if (
        equipment.sword == SwordTier::ENCHANTED
    )
    {
        trail = Color{180, 125, 245, 255};
        highlight = Color{230, 205, 255, 255};
    }

    if (swingAngle > trailStart)
    {
        DrawRing(
            position,
            36, 76,
            trailStart,
            swingAngle,
            40,
            Fade(trail, opacity * 0.12f)
        );

        DrawRing(
            position,
            46, 68,
            trailStart,
            swingAngle,
            40,
            Fade(trail, opacity * 0.35f)
        );

        DrawRing(
            position,
            61, 68,
            trailStart,
            swingAngle,
            40,
            Fade(trail, opacity * 0.75f)
        );

        DrawRing(
            position,
            65, 68,
            trailStart,
            swingAngle,
            40,
            Fade(highlight, opacity)
        );
    }

    float radians =
        swingAngle * 0.0174532925f;

    Vector2 tip{
        position.x + std::cos(radians) * 66,
        position.y + std::sin(radians) * 66
    };

    DrawCircleGradient(
        tip, 16,
        Fade(highlight, opacity * 0.30f),
        BLANK
    );

    DrawCircleV(
        tip, 2.5f,
        Fade(highlight, opacity)
    );
}

void Player::Draw() const
{
    DrawShadow();

    if (IsInvulnerable())
    {
        DrawRing(
            position,
            29, 31,
            0, 360, 32,
            Fade(Theme::GOLD_LIGHT, 0.35f)
        );
    }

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


void Player::SetHealth(int amount)
{
    health = std::clamp(amount, 0, maxHealth);
}


void Player::SetOnIce(bool enabled)
{
    onIce = enabled;
}


void Player::ApplyEquipment(
    const Equipment& newEquipment)
{
    equipment = newEquipment;

    maxHealth = equipment.MaxHealth();
    speed = equipment.MovementSpeed();

    health = std::clamp(
        health, 0, maxHealth
    );
}

const Equipment& Player::GetEquipment() const
{
    return equipment;
}

int Player::GetAttackDamage() const
{
    return equipment.AttackDamage();
}

int Player::GetDamageReduction() const
{
    return equipment.DamageReduction();
}

float Player::GetMovementSpeed() const
{
    return equipment.MovementSpeed();
}
