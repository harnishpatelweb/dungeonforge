#include "AudioManager.h"
#include "ParticleSystem.h"
#include "SpawnData.h"
#include "CombatSystem.h"
#include "Player.h"
#include "Dungeon.h"
#include "Config.h"
#include "Theme.h"
#include "FontManager.h"

#include <algorithm>
#include <cmath>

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

    bossActive = false;
    lastBossHitId = 0;

    if (dungeon.GetLevel() == Config::TOTAL_LEVELS)
    {
        Rectangle arena = dungeon.GetArena();

        Vector2 preferred{640, 350};

        float bestDistance = 1000000.0f;

        Vector2 bestPosition = preferred;

        for (float y = arena.y + 85;
             y <= arena.y + arena.height - 45;
             y += 10)
        {
            for (float x = arena.x + 45;
                 x <= arena.x + arena.width - 45;
                 x += 10)
            {
                Rectangle bounds{
                    x - 27, y - 27, 54, 54
                };

                if (dungeon.Collides(bounds))
                    continue;

                Vector2 spawn = dungeon.GetSpawnPosition();

                if (std::hypot(
                    x - spawn.x,
                    y - spawn.y
                ) < 180)
                    continue;

                float distance = std::hypot(
                    x - preferred.x,
                    y - preferred.y
                );

                if (distance < bestDistance)
                {
                    bestDistance = distance;
                    bestPosition = Vector2{x, y};
                }
            }
        }

        boss.Reset(bestPosition);
        bossActive = true;

        if (bestDistance == 1000000.0f)
        {
            TraceLog(
                LOG_ERROR,
                "No valid boss spawn found"
            );
        }
    }

    for (const EnemySpawn& spawn :
         SpawnData::Enemies(dungeon.GetLevel()))
    {
        Spawn(
            spawn.type,
            spawn.position,
            dungeon
        );
    }

    if (enemies.size() !=
        SpawnData::Enemies(dungeon.GetLevel()).size())
    {
        TraceLog(
            LOG_WARNING,
            "Level %d: Some enemy spawns were blocked",
            dungeon.GetLevel()
        );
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
            player.GetAttackDamage()
        );

        if (enemy.GetHealth() < previousHealth)
        {
            AudioManager::Play(SoundEffect::HIT);

            ParticleSystem::SwordHit(
                enemy.GetPosition()
            );
        }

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
            AudioManager::Play(
                SoundEffect::ENEMY_DEFEAT
            );

            ParticleSystem::EnemyDefeat(
                enemy.GetPosition()
            );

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

    ProcessBossAttack(player, dungeon);

    UpdateBoss(deltaTime, player, dungeon);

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
            AudioManager::Play(SoundEffect::HURT);

            ParticleSystem::PlayerHurt(
                player.GetPosition()
            );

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
    if (bossActive)
        boss.Draw();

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
    return (IsBossAlive() ? 1 : 0) +
        static_cast<int>(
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
    return static_cast<int>(enemies.size()) +
        (bossActive ? 1 : 0);
}


bool CombatSystem::HasBoss() const
{
    return bossActive;
}

bool CombatSystem::IsBossAlive() const
{
    return bossActive && boss.IsAlive();
}

void CombatSystem::DrawBossHUD() const
{
    if (bossActive)
        boss.DrawHealthBar();
}

void CombatSystem::ProcessBossAttack(
    Player& player,
    const Dungeon& dungeon)
{
    if (!IsBossAlive() ||
        !player.IsAlive() ||
        !player.IsAttacking())
    {
        return;
    }

    std::uint64_t attackId =
        player.GetAttackId();

    if (lastBossHitId == attackId)
        return;

    if (!CheckCollisionRecs(
        player.GetAttackBounds(),
        boss.GetBounds()))
    {
        return;
    }

    if (!ClearAttackPath(
        player.GetPosition(),
        boss.GetPosition(),
        dungeon))
    {
        return;
    }

    lastBossHitId = attackId;

    int previousHealth = boss.GetHealth();

    boss.TakeDamage(
        player.GetAttackDamage()
    );

    if (boss.GetHealth() < previousHealth)
    {
        AudioManager::Play(SoundEffect::HIT);

        ParticleSystem::BossHit(
            boss.GetPosition()
        );
    }

    Vector2 position = boss.GetPosition();
    position.y -= 95;

    AddFloatingText(
        position,
        previousHealth - boss.GetHealth(),
        Theme::GOLD_LIGHT
    );

    if (!boss.IsAlive())
    {
        AudioManager::Play(
            SoundEffect::ENEMY_DEFEAT
        );

        ParticleSystem::BossDefeat(
            boss.GetPosition()
        );

        int reward = boss.GetCoinReward();

        coins += reward;

        AddFloatingText(
            boss.GetPosition(),
            reward,
            Theme::ACCENT_GOLD,
            true
        );
    }
}

void CombatSystem::UpdateBoss(
    float deltaTime,
    Player& player,
    const Dungeon& dungeon)
{
    if (!IsBossAlive())
        return;

    int previousHealth = player.GetHealth();

    boss.Update(
        deltaTime,
        dungeon,
        player
    );

    int damage =
        previousHealth - player.GetHealth();

    if (damage > 0)
    {
        AudioManager::Play(SoundEffect::HURT);

        ParticleSystem::PlayerHurt(
            player.GetPosition()
        );

        Vector2 p = player.GetPosition();
        p.y -= 50;

        AddFloatingText(
            p,
            damage,
            Theme::DANGER
        );
    }

    while (boss.ConsumeSummonRequest())
    {
        SpawnBossGuards(dungeon, player);
    }
}

void CombatSystem::SpawnBossGuards(
    const Dungeon& dungeon,
    const Player& player)
{
    Rectangle arena = dungeon.GetArena();

    Vector2 center = boss.GetPosition();

    int spawned = 0;

    for (float radius : {150.0f, 220.0f, 300.0f})
    {
        for (int i = 0; i < 16; ++i)
        {
            float angle = i * 0.39269908f;

            Vector2 position{
                center.x + std::cos(angle) * radius,
                center.y + std::sin(angle) * radius
            };

            Rectangle bounds{
                position.x - 15,
                position.y - 15,
                30, 30
            };

            if (bounds.x < arena.x ||
                bounds.y < arena.y ||
                bounds.x + bounds.width >
                    arena.x + arena.width ||
                bounds.y + bounds.height >
                    arena.y + arena.height ||
                dungeon.Collides(bounds))
            {
                continue;
            }

            Vector2 target = player.GetPosition();

            if (std::hypot(
                position.x - target.x,
                position.y - target.y
            ) < 110)
            {
                continue;
            }

            bool occupied = false;

            for (const Enemy& enemy : enemies)
            {
                if (enemy.IsAlive() &&
                    CheckCollisionRecs(
                        bounds,
                        enemy.GetBounds()
                    ))
                {
                    occupied = true;
                    break;
                }
            }

            if (occupied)
                continue;

            std::size_t before = enemies.size();

            Spawn(
                EnemyType::SKELETON,
                position,
                dungeon
            );

            if (enemies.size() > before)
                ++spawned;

            if (spawned >= 2)
                return;
        }
    }
}
