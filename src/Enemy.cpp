#include "Enemy.h"
#include "Dungeon.h"
#include "Player.h"
#include "Theme.h"

#include <algorithm>
#include <cmath>
#include <queue>
#include <array>

namespace
{
    float Distance(Vector2 a, Vector2 b)
    {
        float dx = b.x - a.x;
        float dy = b.y - a.y;

        return std::sqrt(dx * dx + dy * dy);
    }

    Rectangle BoundsAt(Vector2 p)
    {
        return Rectangle{
            p.x - 15,
            p.y - 15,
            30,
            30
        };
    }

    constexpr float ATTACK_DURATION = 0.35f;
    constexpr float DEATH_DURATION = 0.65f;
}

Enemy::Enemy(
    EnemyType enemyType,
    Vector2 spawnPosition)
    : type(enemyType),
      state(EnemyState::IDLE),
      position(spawnPosition),
      health(0),
      maxHealth(0),
      damage(0),
      coinReward(0),
      speed(0),
      attackRange(0),
      detectionRange(0),
      animationTime(0),
      attackCooldown(0),
      attackTimer(0),
      damageFlashTimer(0),
      deathTimer(0),
      pathTimer(0)
{
    ConfigureStats();
    health = maxHealth;
}

void Enemy::ConfigureStats()
{
    switch (type)
    {
        case EnemyType::SLIME:
            maxHealth = 30;
            damage = 5;
            speed = 65.0f;
            attackRange = 38.0f;
            detectionRange = 340.0f;
            coinReward = 10;
            break;

        case EnemyType::SKELETON:
            maxHealth = 60;
            damage = 10;
            speed = 95.0f;
            attackRange = 48.0f;
            detectionRange = 420.0f;
            coinReward = 20;
            break;

        case EnemyType::WRAITH:
            maxHealth = 80;
            damage = 15;
            speed = 125.0f;
            attackRange = 46.0f;
            detectionRange = 500.0f;
            coinReward = 30;
            break;
    }
}

void Enemy::RebuildPath(
    Vector2 target,
    const Dungeon& dungeon)
{
    constexpr int CELL = 20;
    constexpr int COLS = 58;
    constexpr int ROWS = 25;
    constexpr int COUNT = COLS * ROWS;

    Rectangle arena = dungeon.GetArena();

    path.clear();

    auto cellPosition = [&](int index)
    {
        return Vector2{
            arena.x + (index % COLS) * CELL + CELL / 2.0f,
            arena.y + (index / COLS) * CELL + CELL / 2.0f
        };
    };

    auto cellIndex = [&](Vector2 p)
    {
        int x = std::clamp(
            static_cast<int>((p.x - arena.x) / CELL),
            0, COLS - 1
        );

        int y = std::clamp(
            static_cast<int>((p.y - arena.y) / CELL),
            0, ROWS - 1
        );

        return y * COLS + x;
    };

    auto walkable = [&](int index)
    {
        Vector2 p = cellPosition(index);
        Rectangle b = BoundsAt(p);

        return b.x >= arena.x &&
               b.y >= arena.y &&
               b.x + b.width <= arena.x + arena.width &&
               b.y + b.height <= arena.y + arena.height &&
               !dungeon.Collides(b);
    };

    auto nearestWalkable = [&](Vector2 p)
    {
        int best = -1;
        float bestDistance = 1000000.0f;

        for (int i = 0; i < COUNT; ++i)
        {
            if (!walkable(i))
                continue;

            float d = Distance(p, cellPosition(i));

            if (d < bestDistance)
            {
                bestDistance = d;
                best = i;
            }
        }

        return best;
    };

    int start = cellIndex(position);
    int goal = cellIndex(target);

    if (!walkable(start))
        start = nearestWalkable(position);

    if (!walkable(goal))
        goal = nearestWalkable(target);

    if (start < 0 || goal < 0)
        return;

    std::array<int, COUNT> parent;
    parent.fill(-1);

    std::queue<int> frontier;

    frontier.push(start);
    parent[start] = start;

    constexpr int DX[] = {1, -1, 0, 0};
    constexpr int DY[] = {0, 0, 1, -1};

    while (!frontier.empty())
    {
        int current = frontier.front();
        frontier.pop();

        if (current == goal)
            break;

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

    if (parent[goal] == -1)
        return;

    for (int current = goal;
         current != start;
         current = parent[current])
    {
        path.push_back(cellPosition(current));
    }

    std::reverse(path.begin(), path.end());
}

void Enemy::MoveToward(
    Vector2 target,
    float deltaTime,
    const Dungeon& dungeon)
{
    float dx = target.x - position.x;
    float dy = target.y - position.y;

    float length = std::sqrt(dx * dx + dy * dy);

    if (length < 1.0f)
        return;

    float step = std::min(
        speed * deltaTime,
        length
    );

    Rectangle arena = dungeon.GetArena();

    float oldX = position.x;

    position.x += dx / length * step;

    position.x = std::clamp(
        position.x,
        arena.x + 16,
        arena.x + arena.width - 16
    );

    if (dungeon.Collides(GetBounds()))
        position.x = oldX;

    float oldY = position.y;

    position.y += dy / length * step;

    position.y = std::clamp(
        position.y,
        arena.y + 16,
        arena.y + arena.height - 16
    );

    if (dungeon.Collides(GetBounds()))
        position.y = oldY;
}

void Enemy::Update(
    float deltaTime,
    const Dungeon& dungeon,
    Player& player)
{
    deltaTime = std::clamp(
        deltaTime, 0.0f, 0.05f
    );

    animationTime += deltaTime;

    if (!IsAlive())
    {
        deathTimer += deltaTime;
        return;
    }

    damageFlashTimer = std::max(
        0.0f,
        damageFlashTimer - deltaTime
    );

    attackCooldown = std::max(
        0.0f,
        attackCooldown - deltaTime
    );

    if (!player.IsAlive())
    {
        state = EnemyState::IDLE;
        return;
    }

    Vector2 target = player.GetPosition();

    float distance = Distance(position, target);

    bool clearAttack = true;

    for (const Obstacle& obstacle : dungeon.GetObstacles())
    {
        Rectangle b = obstacle.bounds;

        Vector2 corners[] = {
            {b.x, b.y},
            {b.x + b.width, b.y},
            {b.x + b.width, b.y + b.height},
            {b.x, b.y + b.height}
        };

        for (int i = 0; i < 4; ++i)
        {
            if (CheckCollisionLines(
                    position,
                    target,
                    corners[i],
                    corners[(i + 1) % 4],
                    nullptr))
            {
                clearAttack = false;
                break;
            }
        }

        if (!clearAttack)
            break;
    }

    if (state == EnemyState::ATTACKING)
    {
        attackTimer -= deltaTime;

        if (attackTimer <= 0.0f)
        {
            if (distance <= attackRange + 10 &&
                clearAttack)
            {
                player.TakeDamage(damage);
            }

            attackCooldown = 1.2f;
            state = EnemyState::CHASING;
        }

        return;
    }

    if (distance > detectionRange)
    {
        state = EnemyState::IDLE;
        path.clear();
        pathTimer = 0;
        return;
    }

    if (distance <= attackRange && clearAttack)
    {
        if (attackCooldown <= 0.0f)
        {
            state = EnemyState::ATTACKING;
            attackTimer = ATTACK_DURATION;
        }
        else
        {
            state = EnemyState::IDLE;
        }

        return;
    }

    state = EnemyState::CHASING;

    pathTimer -= deltaTime;

    if (pathTimer <= 0.0f)
    {
        RebuildPath(target, dungeon);
        pathTimer = 0.5f;
    }

    while (!path.empty() &&
           Distance(position, path.front()) < 5.0f)
    {
        path.erase(path.begin());
    }

    if (!path.empty())
    {
        MoveToward(
            path.front(),
            deltaTime,
            dungeon
        );
    }
    else
    {
        MoveToward(target, deltaTime, dungeon);
    }
}

void Enemy::TakeDamage(int amount)
{
    if (!IsAlive() || amount <= 0)
        return;

    health = std::max(0, health - amount);

    damageFlashTimer = 0.15f;

    if (health == 0)
    {
        state = EnemyState::DEFEATED;
        deathTimer = 0.0f;
        path.clear();
    }
}

bool Enemy::IsAlive() const
{
    return health > 0;
}

bool Enemy::IsFinished() const
{
    return !IsAlive() &&
           deathTimer >= DEATH_DURATION;
}

int Enemy::GetHealth() const
{
    return health;
}

int Enemy::GetMaxHealth() const
{
    return maxHealth;
}

int Enemy::GetCoinReward() const
{
    return coinReward;
}

Vector2 Enemy::GetPosition() const
{
    return position;
}

Rectangle Enemy::GetBounds() const
{
    return BoundsAt(position);
}

void Enemy::DrawSlime() const
{
    float x = position.x;
    float y = position.y;

    float bounce =
        std::sin(animationTime * 7.0f) * 3.0f;

    Color body = damageFlashTimer > 0
        ? WHITE
        : Color{62, 165, 77, 255};

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y + 12),
        23, 8,
        Fade(BLACK, 0.5f)
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y - bounce),
        22, 19 + bounce,
        Color{25, 75, 39, 255}
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y - bounce - 2),
        19, 16 + bounce,
        body
    );

    DrawEllipse(
        static_cast<int>(x - 7),
        static_cast<int>(y - 9 - bounce),
        7, 4,
        Fade(WHITE, 0.35f)
    );

    DrawCircleV(
        Vector2{x - 7, y - 2 - bounce},
        4, Theme::BACKGROUND
    );

    DrawCircleV(
        Vector2{x + 7, y - 2 - bounce},
        4, Theme::BACKGROUND
    );

    DrawCircleV(
        Vector2{x - 6, y - 3 - bounce},
        1.5f, WHITE
    );

    DrawCircleV(
        Vector2{x + 8, y - 3 - bounce},
        1.5f, WHITE
    );
}

void Enemy::DrawSkeleton() const
{
    float x = position.x;
    float y = position.y;

    float bob =
        std::sin(animationTime * 10.0f) * 2.0f;

    float stride = state == EnemyState::CHASING
        ? std::sin(animationTime * 10.0f) * 5
        : 0.0f;

    Color bone = damageFlashTimer > 0
        ? WHITE
        : Color{202, 194, 170, 255};

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y + 20),
        20, 7,
        Fade(BLACK, 0.5f)
    );

    DrawLineEx(
        Vector2{x - 6, y + 8},
        Vector2{x - 8, y + 22 + stride},
        5, bone
    );

    DrawLineEx(
        Vector2{x + 6, y + 8},
        Vector2{x + 8, y + 22 - stride},
        5, bone
    );

    DrawRectangleRounded(
        Rectangle{x - 12, y - 10 + bob, 24, 25},
        0.25f, 5,
        Color{72, 65, 57, 255}
    );

    for (int i = 0; i < 4; ++i)
    {
        DrawRectangleRec(
            Rectangle{
                x - 10,
                y - 8 + i * 5 + bob,
                20, 3
            },
            bone
        );
    }

    DrawLineEx(
        Vector2{x - 12, y - 5},
        Vector2{x - 20, y + 10},
        5, bone
    );

    DrawLineEx(
        Vector2{x + 12, y - 5},
        Vector2{x + 20, y + 5},
        5, bone
    );

    DrawRectangleRounded(
        Rectangle{x - 14, y - 33 + bob, 28, 26},
        0.45f, 8, bone
    );

    DrawCircleV(
        Vector2{x - 6, y - 22 + bob},
        5, Theme::BACKGROUND
    );

    DrawCircleV(
        Vector2{x + 6, y - 22 + bob},
        5, Theme::BACKGROUND
    );

    DrawCircleV(
        Vector2{x - 6, y - 22 + bob},
        2, Theme::DANGER
    );

    DrawCircleV(
        Vector2{x + 6, y - 22 + bob},
        2, Theme::DANGER
    );

    for (int i = 0; i < 4; ++i)
    {
        DrawRectangleRec(
            Rectangle{
                x - 7 + i * 4,
                y - 13 + bob,
                2, 5
            },
            Theme::BACKGROUND
        );
    }

    DrawLineEx(
        Vector2{x + 20, y + 5},
        Vector2{x + 35, y - 24},
        5,
        Color{135, 143, 153, 255}
    );

    DrawLineEx(
        Vector2{x + 13, y},
        Vector2{x + 26, y + 8},
        4,
        Theme::GOLD_DARK
    );
}

void Enemy::DrawWraith() const
{
    float x = position.x;

    float y = position.y +
        std::sin(animationTime * 4.0f) * 5;

    Color purple = damageFlashTimer > 0
        ? WHITE
        : Color{105, 67, 155, 255};

    DrawCircleGradient(
        Vector2{x, y},
        48,
        Fade(Color{145, 65, 230, 255}, 0.22f),
        BLANK
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y + 28),
        21, 7,
        Fade(BLACK, 0.35f)
    );

    DrawTriangle(
        Vector2{x, y - 20},
        Vector2{x - 23, y + 22},
        Vector2{x + 23, y + 22},
        Color{53, 30, 83, 255}
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y),
        19, 25,
        purple
    );

    DrawCircleV(
        Vector2{x, y - 15},
        17,
        Color{47, 25, 70, 255}
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y - 12),
        11, 12,
        Theme::BACKGROUND
    );

    for (int i = -1; i <= 1; i += 2)
    {
        Vector2 eye{x + i * 5.0f, y - 14};

        DrawCircleGradient(
            eye, 10,
            Fade(Color{195, 110, 255, 255}, 0.5f),
            BLANK
        );

        DrawCircleV(
            eye, 3,
            Color{220, 160, 255, 255}
        );
    }

    for (int i = 0; i < 5; ++i)
    {
        float px = x +
            std::sin(animationTime * 2 + i) * 20;

        float py = y + 20 +
            std::cos(animationTime * 3 + i) * 9;

        DrawCircleV(
            Vector2{px, py},
            2,
            Fade(purple, 0.45f)
        );
    }
}

void Enemy::DrawHealthBar() const
{
    Rectangle bar{
        position.x - 23,
        position.y - 47,
        46, 6
    };

    float ratio =
        static_cast<float>(health) / maxHealth;

    DrawRectangleRec(
        bar,
        Color{60, 22, 27, 255}
    );

    DrawRectangleRec(
        Rectangle{
            bar.x + 1,
            bar.y + 1,
            44 * ratio,
            4
        },
        Theme::HEALTH
    );

    DrawRectangleLinesEx(
        bar, 1,
        Theme::GOLD_DARK
    );
}

void Enemy::DrawDefeatEffect() const
{
    float progress = std::clamp(
        deathTimer / DEATH_DURATION,
        0.0f, 1.0f
    );

    float opacity = 1.0f - progress;

    for (int i = 0; i < 12; ++i)
    {
        float angle = i * 0.5235988f;

        float radius = 10 + progress * 42;

        DrawCircleV(
            Vector2{
                position.x + std::cos(angle) * radius,
                position.y + std::sin(angle) * radius
            },
            3.0f * opacity,
            Fade(Theme::ACCENT_GOLD, opacity)
        );
    }
}

void Enemy::Draw() const
{
    if (!IsAlive())
    {
        if (!IsFinished())
            DrawDefeatEffect();

        return;
    }

    if (state == EnemyState::ATTACKING)
    {
        DrawRing(
            position,
            attackRange - 3,
            attackRange,
            0, 360, 32,
            Fade(Theme::DANGER, 0.85f)
        );
    }

    switch (type)
    {
        case EnemyType::SLIME:
            DrawSlime();
            break;

        case EnemyType::SKELETON:
            DrawSkeleton();
            break;

        case EnemyType::WRAITH:
            DrawWraith();
            break;
    }

    DrawHealthBar();
}
