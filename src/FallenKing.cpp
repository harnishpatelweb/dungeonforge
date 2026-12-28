#include "AudioManager.h"
#include "ParticleSystem.h"
#include "FallenKing.h"
#include "Dungeon.h"
#include "Player.h"
#include "FontManager.h"
#include "Theme.h"

#include <algorithm>
#include <cmath>
#include <queue>
#include <array>

namespace
{
    constexpr float BODY_RADIUS = 27.0f;

    float Distance(Vector2 a, Vector2 b)
    {
        float dx = b.x - a.x;
        float dy = b.y - a.y;

        return std::sqrt(dx * dx + dy * dy);
    }

    bool ClearPath(
        Vector2 a,
        Vector2 b,
        const Dungeon& dungeon)
    {
        for (const Obstacle& obstacle :
             dungeon.GetObstacles())
        {
            Rectangle r = obstacle.bounds;

            Vector2 corners[] = {
                {r.x, r.y},
                {r.x + r.width, r.y},
                {r.x + r.width, r.y + r.height},
                {r.x, r.y + r.height}
            };

            for (int i = 0; i < 4; ++i)
            {
                if (CheckCollisionLines(
                    a, b,
                    corners[i],
                    corners[(i + 1) % 4],
                    nullptr))
                {
                    return false;
                }
            }
        }

        return true;
    }
}

FallenKing::FallenKing() = default;

void FallenKing::Reset(Vector2 spawn)
{
    position = spawn;

    health = BossRules::MAX_HEALTH;
    state = BossState::PURSUING;

    timer = 0;
    animationTime = 0;
    damageFlash = 0;
    impactTimer = 0;

    attackRadius = 85;
    attackDamage = 18;

    summonedWrath = false;
    summonedFinal = false;
    pendingSummons = 0;
    pathTimer = 0;
    path.clear();
}

bool FallenKing::IsAlive() const
{
    return health > 0;
}

int FallenKing::GetHealth() const
{
    return health;
}

int FallenKing::GetMaxHealth() const
{
    return BossRules::MAX_HEALTH;
}

int FallenKing::GetCoinReward() const
{
    return BossRules::GOLD_REWARD;
}

Vector2 FallenKing::GetPosition() const
{
    return position;
}

Rectangle FallenKing::GetBounds() const
{
    return Rectangle{
        position.x - BODY_RADIUS,
        position.y - BODY_RADIUS,
        BODY_RADIUS * 2,
        BODY_RADIUS * 2
    };
}

BossRules::Phase FallenKing::GetPhase() const
{
    return BossRules::GetPhase(health);
}

void FallenKing::TakeDamage(int amount)
{
    if (!IsAlive() || amount <= 0)
        return;

    health = BossRules::ApplyDamage(
        health, amount
    );

    damageFlash = 0.16f;

    if (!IsAlive())
    {
        state = BossState::DEFEATED;
        pendingSummons = 0;
        return;
    }

    if (health <= BossRules::WRATH_THRESHOLD && !summonedWrath)
    {
        summonedWrath = true;
        ++pendingSummons;
    }

    if (health <= BossRules::FINAL_THRESHOLD && !summonedFinal)
    {
        summonedFinal = true;
        ++pendingSummons;
    }
}

bool FallenKing::ConsumeSummonRequest()
{
    if (pendingSummons <= 0)
        return false;

    --pendingSummons;
    return true;
}

void FallenKing::MoveToward(
    Vector2 target,
    float deltaTime,
    const Dungeon& dungeon)
{
    float dx = target.x - position.x;
    float dy = target.y - position.y;

    float distance =
        std::sqrt(dx * dx + dy * dy);

    if (distance < 1.0f)
        return;

    auto stats = BossRules::GetStats(GetPhase());

    float step = std::min(
        stats.speed * deltaTime,
        distance
    );

    Rectangle arena = dungeon.GetArena();

    float oldX = position.x;

    position.x = std::clamp(
        position.x + dx / distance * step,
        arena.x + BODY_RADIUS,
        arena.x + arena.width - BODY_RADIUS
    );

    if (dungeon.Collides(GetBounds()))
        position.x = oldX;

    float oldY = position.y;

    position.y = std::clamp(
        position.y + dy / distance * step,
        arena.y + BODY_RADIUS,
        arena.y + arena.height - BODY_RADIUS
    );

    if (dungeon.Collides(GetBounds()))
        position.y = oldY;
}

void FallenKing::Update(
    float deltaTime,
    const Dungeon& dungeon,
    Player& player)
{
    deltaTime = std::clamp(
        deltaTime, 0.0f, 0.05f
    );

    animationTime += deltaTime;

    damageFlash = std::max(
        0.0f, damageFlash - deltaTime
    );

    impactTimer = std::max(
        0.0f, impactTimer - deltaTime
    );

    if (!IsAlive() || !player.IsAlive())
        return;

    auto stats = BossRules::GetStats(GetPhase());

    Vector2 target = player.GetPosition();

    float distance = Distance(
        position, target
    );

    switch (state)
    {
        case BossState::PURSUING:

            if (distance <= stats.attackRadius - 15 &&
                ClearPath(position, target, dungeon))
            {
                state = BossState::WINDUP;

                timer = stats.windup;

                attackRadius = stats.attackRadius;
                attackDamage = stats.damage;
            }
            else
            {
                pathTimer -= deltaTime;

                if (pathTimer <= 0)
                {
                    RebuildPath(target, dungeon);
                    pathTimer = 0.45f;
                }

                while (!path.empty() &&
                    Distance(position, path.front()) < 5)
                {
                    path.erase(path.begin());
                }

                MoveToward(
                    path.empty() ? target : path.front(),
                    deltaTime,
                    dungeon
                );
            }

            break;

        case BossState::WINDUP:

            timer -= deltaTime;

            if (timer <= 0)
            {
                if (distance <= attackRadius &&
                    ClearPath(
                        position, target, dungeon
                    ))
                {
                    player.TakeDamage(
                        attackDamage
                    );
                }

                impactTimer = 0.35f;

                ParticleSystem::BossImpact(
                    position
                );

                AudioManager::Play(
                    SoundEffect::BOSS_IMPACT
                );

                state = BossState::RECOVERING;
                timer = stats.recovery;
            }

            break;

        case BossState::RECOVERING:

            timer -= deltaTime;

            if (timer <= 0)
                state = BossState::PURSUING;

            break;

        case BossState::DEFEATED:
            break;
    }
}

void FallenKing::DrawAttackWarning() const
{
    if (state == BossState::WINDUP)
    {
        float pulse =
            0.55f +
            std::sin(animationTime * 16) * 0.25f;

        DrawCircleV(
            position,
            attackRadius,
            Fade(RED, 0.13f)
        );

        DrawRing(
            position,
            attackRadius - 4,
            attackRadius,
            0, 360, 64,
            Fade(RED, pulse)
        );

        FontManager::DrawCentered(
            "DANGER",
            position.x,
            position.y - 92,
            17,
            Theme::DANGER
        );
    }

    if (impactTimer > 0)
    {
        float progress =
            1.0f - impactTimer / 0.35f;

        float radius = std::max(
            5.0f,
            attackRadius * progress
        );

        DrawRing(
            position,
            std::max(0.0f, radius - 6),
            radius,
            0, 360, 64,
            Fade(
                ORANGE,
                1.0f - progress
            )
        );
    }
}

void FallenKing::DrawCharacter() const
{
    float x = position.x;

    float y = position.y +
        std::sin(animationTime * 4) * 2;

    Color metal = damageFlash > 0
        ? WHITE
        : Color{72, 75, 86, 255};

    Color gold{190, 151, 77, 255};
    Color cape{102, 26, 40, 255};

    float aura =
        GetPhase() == BossRules::Phase::FINAL_STAND
        ? 0.40f : 0.18f;

    DrawCircleGradient(
        position, 95,
        Fade(RED, aura),
        BLANK
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y + 35),
        38, 12,
        Fade(BLACK, 0.65f)
    );

    DrawTriangle(
        Vector2{x, y - 30},
        Vector2{x - 42, y + 36},
        Vector2{x + 42, y + 36},
        cape
    );

    for (int i = -1; i <= 1; i += 2)
    {
        DrawRectangleRounded(
            Rectangle{
                x + i * 13 - 9,
                y + 15,
                18, 25
            },
            0.25f, 4,
            metal
        );
    }

    Rectangle chest{
        x - 24, y - 23,
        48, 49
    };

    DrawRectangleRounded(
        chest, 0.25f, 6, metal
    );

    DrawRectangleLinesEx(
        chest, 2, gold
    );

    for (int i = -1; i <= 1; i += 2)
    {
        DrawCircleV(
            Vector2{x + i * 27, y - 15},
            16, gold
        );

        DrawCircleV(
            Vector2{x + i * 27, y - 15},
            12, metal
        );
    }

    DrawPoly(
        Vector2{x, y},
        4, 13, 0, gold
    );

    DrawPoly(
        Vector2{x, y},
        4, 7, 0, RED
    );

    Rectangle helmet{
        x - 23, y - 61,
        46, 42
    };

    DrawRectangleRounded(
        helmet, 0.25f, 6, metal
    );

    DrawRectangleLinesEx(
        helmet, 2, gold
    );

    DrawRectangleRec(
        Rectangle{x - 16, y - 47, 32, 13},
        Theme::BACKGROUND
    );

    DrawRectangleRec(
        Rectangle{x - 12, y - 44, 8, 4},
        RED
    );

    DrawRectangleRec(
        Rectangle{x + 4, y - 44, 8, 4},
        RED
    );

    DrawRectangleRec(
        Rectangle{x - 24, y - 65, 48, 9},
        gold
    );

    for (int i = -1; i <= 1; ++i)
    {
        float cx = x + i * 16;

        DrawTriangle(
            Vector2{cx - 8, y - 62},
            Vector2{cx + 8, y - 62},
            Vector2{
                cx,
                y - 79 - (i == 0 ? 5 : 0)
            },
            gold
        );
    }

    DrawCircleV(
        Vector2{x, y - 63},
        4, RED
    );

    float angle =
        state == BossState::WINDUP
        ? -1.65f
        : -0.8f;

    Vector2 hand{x + 32, y + 13};

    Vector2 tip{
        hand.x + std::cos(angle) * 76,
        hand.y + std::sin(angle) * 76
    };

    DrawLineEx(
        hand, tip, 22,
        Fade(RED, aura)
    );

    DrawLineEx(
        hand, tip, 13, gold
    );

    DrawLineEx(
        hand, tip, 9,
        Color{160, 165, 175, 255}
    );

    DrawLineEx(
        hand, tip, 3, RED
    );

    DrawLineEx(
        Vector2{hand.x - 13, hand.y - 5},
        Vector2{hand.x + 13, hand.y + 5},
        7, gold
    );
}

void FallenKing::Draw() const
{
    if (!IsAlive())
        return;

    DrawAttackWarning();
    DrawCharacter();
}

void FallenKing::DrawHealthBar() const
{
    DrawRectangleRec(
        Rectangle{385, 0, 510, 88},
        Theme::PANEL
    );

    FontManager::DrawCentered(
        "THE FALLEN KING",
        640, 5, 25,
        Theme::ACCENT_GOLD
    );

    Rectangle bar{410, 36, 460, 22};

    float ratio =
        static_cast<float>(health) /
        BossRules::MAX_HEALTH;

    DrawRectangleRec(
        bar,
        Color{65, 25, 31, 255}
    );

    if (health > 0)
    {
        DrawRectangleGradientV(
            412, 38,
            static_cast<int>(456 * ratio),
            18,
            Color{220, 65, 65, 255},
            Color{120, 20, 30, 255}
        );
    }

    DrawRectangleLinesEx(
        bar, 2, Theme::GOLD_DARK
    );

    for (int i = 1; i <= 2; ++i)
    {
        float x = bar.x + bar.width * i / 3.0f;

        DrawLineEx(
            Vector2{x, bar.y},
            Vector2{x, bar.y + bar.height},
            1, Theme::GOLD_DARK
        );
    }

    FontManager::DrawCentered(
        TextFormat(
            "%d / %d HP",
            health,
            BossRules::MAX_HEALTH
        ),
        640, 39, 15, WHITE
    );

    FontManager::DrawCentered(
        BossRules::PhaseName(GetPhase()),
        640, 64, 17,
        Theme::GOLD_LIGHT
    );
}


void FallenKing::RebuildPath(
    Vector2 target,
    const Dungeon& dungeon)
{
    constexpr int CELL = 20;
    constexpr int COLS = 58;
    constexpr int ROWS = 25;
    constexpr int COUNT = COLS * ROWS;

    Rectangle arena = dungeon.GetArena();

    path.clear();

    auto point = [&](int index)
    {
        return Vector2{
            arena.x + (index % COLS) * CELL + 10,
            arena.y + (index / COLS) * CELL + 10
        };
    };

    auto walkable = [&](int index)
    {
        Vector2 p = point(index);

        Rectangle b{
            p.x - BODY_RADIUS,
            p.y - BODY_RADIUS,
            BODY_RADIUS * 2,
            BODY_RADIUS * 2
        };

        return b.x >= arena.x &&
               b.y >= arena.y &&
               b.x + b.width <= arena.x + arena.width &&
               b.y + b.height <= arena.y + arena.height &&
               !dungeon.Collides(b);
    };

    auto nearest = [&](Vector2 p)
    {
        int best = -1;
        float distance = 1000000.0f;

        for (int i = 0; i < COUNT; ++i)
        {
            if (!walkable(i))
                continue;

            float d = Distance(p, point(i));

            if (d < distance)
            {
                distance = d;
                best = i;
            }
        }

        return best;
    };

    int start = nearest(position);

    if (start < 0)
        return;

    std::array<int, COUNT> parent;
    parent.fill(-1);

    std::queue<int> frontier;

    frontier.push(start);
    parent[start] = start;

    constexpr int DX[] = {1, -1, 0, 0};
    constexpr int DY[] = {0, 0, 1, -1};

    int best = start;
    float bestDistance = Distance(point(start), target);

    while (!frontier.empty())
    {
        int current = frontier.front();
        frontier.pop();

        float d = Distance(point(current), target);

        if (d < bestDistance)
        {
            bestDistance = d;
            best = current;
        }

        int x = current % COLS;
        int y = current / COLS;

        for (int i = 0; i < 4; ++i)
        {
            int nx = x + DX[i];
            int ny = y + DY[i];

            if (nx < 0 || nx >= COLS ||
                ny < 0 || ny >= ROWS)
                continue;

            int next = ny * COLS + nx;

            if (parent[next] != -1 ||
                !walkable(next))
                continue;

            parent[next] = current;
            frontier.push(next);
        }
    }

    for (int current = best;
         current != start;
         current = parent[current])
    {
        path.push_back(point(current));
    }

    path.push_back(point(start));

    std::reverse(path.begin(), path.end());
}
