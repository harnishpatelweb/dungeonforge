#include "CombatSystem.h"
#include "Player.h"
#include "Dungeon.h"
#include "Config.h"
#include "Theme.h"
#include "FontManager.h"

#include <algorithm>

namespace
{
    constexpr float TEXT_DURATION = 0.85f;

    bool ClearAttackPath(
        Vector2 start,
        Vector2 end,
        const Dungeon& dungeon)
    {
        for (const Obstacle& obstacle :
             dungeon.GetObstacles())
        {
            Rectangle b = obstacle.bounds;

            if (CheckCollisionPointRec(start, b) ||
                CheckCollisionPointRec(end, b))
            {
                return false;
            }

            Vector2 corners[] = {
                {b.x, b.y},
                {b.x + b.width, b.y},
                {b.x + b.width, b.y + b.height},
                {b.x, b.y + b.height}
            };

            for (int i = 0; i < 4; ++i)
            {
                if (CheckCollisionLines(
                    start,
                    end,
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

CombatSystem::CombatSystem()
    : coins(0)
{
}

void CombatSystem::Spawn(
    EnemyType type,
    Vector2 position,
    const Dungeon& dungeon)
{
    Rectangle bounds{
        position.x - 15,
        position.y - 15,
        30, 30
    };

    Rectangle arena = dungeon.GetArena();

    if (bounds.x < arena.x ||
        bounds.y < arena.y ||
        bounds.x + bounds.width >
            arena.x + arena.width ||
        bounds.y + bounds.height >
            arena.y + arena.height ||
        dungeon.Collides(bounds))
    {
        return;
    }

    enemies.emplace_back(type, position);
    lastHitIds.push_back(0);
}

void CombatSystem::Reset(const Dungeon& dungeon)
{
    enemies.clear();
    lastHitIds.clear();
    floatingTexts.clear();

    coins = 0;

    switch (dungeon.GetLevel())
    {
        case 1:
            Spawn(
                EnemyType::SLIME,
                Vector2{190, 350},
                dungeon
            );

            Spawn(
                EnemyType::SLIME,
                Vector2{1090, 350},
                dungeon
            );

            Spawn(
                EnemyType::SKELETON,
                Vector2{640, 220},
                dungeon
            );
            break;

        case 2:
            Spawn(
                EnemyType::SLIME,
                Vector2{190, 300},
                dungeon
            );

            Spawn(
                EnemyType::SKELETON,
                Vector2{410, 480},
                dungeon
            );

            Spawn(
                EnemyType::SKELETON,
                Vector2{640, 240},
                dungeon
            );

            Spawn(
                EnemyType::WRAITH,
                Vector2{1100, 300},
                dungeon
            );
            break;

        case 3:
            Spawn(
                EnemyType::SKELETON,
                Vector2{200, 350},
                dungeon
            );

            Spawn(
                EnemyType::SKELETON,
                Vector2{1080, 350},
                dungeon
            );

            Spawn(
                EnemyType::WRAITH,
                Vector2{520, 250},
                dungeon
            );

            Spawn(
                EnemyType::WRAITH,
                Vector2{760, 250},
                dungeon
            );

            Spawn(
                EnemyType::WRAITH,
                Vector2{640, 190},
                dungeon
            );
            break;
    }
}

void CombatSystem::ProcessPlayerAttack(
    Player& player,
    const Dungeon& dungeon)
{
    if (!player.IsAlive() ||
        !player.IsAttacking())
    {
        return;
    }

    std::uint64_t attackId =
        player.GetAttackId();

    Rectangle attackBounds =
        player.GetAttackBounds();

    for (std::size_t i = 0;
         i < enemies.size();
         ++i)
    {
        Enemy& enemy = enemies[i];

        if (!enemy.IsAlive() ||
            lastHitIds[i] == attackId)
        {
            continue;
        }

        if (!CheckCollisionRecs(
                attackBounds,
                enemy.GetBounds()))
        {
            continue;
        }

        if (!ClearAttackPath(
                player.GetPosition(),
                enemy.GetPosition(),
                dungeon))
        {
            continue;
        }

        lastHitIds[i] = attackId;

        int previousHealth = enemy.GetHealth();

        enemy.TakeDamage(
            Config::PLAYER_ATTACK_DAMAGE
        );

        int damage =
            previousHealth - enemy.GetHealth();

        Vector2 position = enemy.GetPosition();
        position.y -= 45;

        AddFloatingText(
            position,
            damage,
            Theme::GOLD_LIGHT
        );

        if (!enemy.IsAlive())
        {
            int reward = enemy.GetCoinReward();

            coins += reward;

            position.x += 25;
            position.y -= 20;

            AddFloatingText(
                position,
                reward,
                Theme::ACCENT_GOLD,
                true
            );
        }
    }
}

void CombatSystem::AddFloatingText(
    Vector2 position,
    int amount,
    Color color,
    bool reward)
{
    floatingTexts.push_back(
        FloatingText{
            position,
            amount,
            TEXT_DURATION,
            color,
            reward
        }
    );
}

void CombatSystem::UpdateFloatingTexts(
    float deltaTime)
{
    for (FloatingText& text : floatingTexts)
    {
        text.position.y -= 45 * deltaTime;
        text.lifetime -= deltaTime;
    }

    floatingTexts.erase(
        std::remove_if(
            floatingTexts.begin(),
            floatingTexts.end(),
            [](const FloatingText& text)
            {
                return text.lifetime <= 0;
            }
        ),
        floatingTexts.end()
    );
}

void CombatSystem::Update(
    float deltaTime,
    Player& player,
    Dungeon& dungeon)
{
    deltaTime = std::clamp(
        deltaTime, 0.0f, 0.05f
    );

    UpdateFloatingTexts(deltaTime);

    ProcessPlayerAttack(player, dungeon);

    for (Enemy& enemy : enemies)
    {
        int previousHealth = player.GetHealth();

        enemy.Update(
            deltaTime,
            dungeon,
            player
        );

        int damage =
            previousHealth - player.GetHealth();

        if (damage > 0)
        {
            Vector2 position =
                player.GetPosition();

            position.y -= 50;

            AddFloatingText(
                position,
                damage,
                Theme::DANGER
            );
        }
    }

    dungeon.SetExitUnlocked(
        GetRemainingEnemies() == 0
    );
}

void CombatSystem::Draw() const
{
    for (const Enemy& enemy : enemies)
    {
        enemy.Draw();
    }

    for (const FloatingText& text : floatingTexts)
    {
        float opacity = std::clamp(
            text.lifetime / TEXT_DURATION,
            0.0f, 1.0f
        );

        const char* label = text.reward
            ? TextFormat("+%d coins", text.amount)
            : TextFormat("-%d", text.amount);

        FontManager::DrawCentered(
            label,
            text.position.x + 1,
            text.position.y + 2,
            23,
            Fade(BLACK, opacity)
        );

        FontManager::DrawCentered(
            label,
            text.position.x,
            text.position.y,
            23,
            Fade(text.color, opacity)
        );
    }
}

int CombatSystem::GetCoins() const
{
    return coins;
}

int CombatSystem::GetRemainingEnemies() const
{
    return static_cast<int>(
        std::count_if(
            enemies.begin(),
            enemies.end(),
            [](const Enemy& enemy)
            {
                return enemy.IsAlive();
            }
        )
    );
}

int CombatSystem::GetTotalEnemies() const
{
    return static_cast<int>(enemies.size());
}
