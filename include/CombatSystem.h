#pragma once

#include "Enemy.h"
#include "FallenKing.h"
#include "raylib.h"

#include <vector>
#include <cstdint>

class Player;
class Dungeon;

struct FloatingText
{
    Vector2 position;
    int amount;
    float lifetime;
    Color color;
    bool reward;
};

class CombatSystem
{
public:
    CombatSystem();

    void Reset(const Dungeon& dungeon);

    void Update(
        float deltaTime,
        Player& player,
        Dungeon& dungeon
    );

    void Draw() const;

    int GetCoins() const;
    int GetRemainingEnemies() const;
    int GetTotalEnemies() const;

    bool HasBoss() const;
    bool IsBossAlive() const;
    void DrawBossHUD() const;

private:
    std::vector<Enemy> enemies;
    std::vector<std::uint64_t> lastHitIds;
    std::vector<FloatingText> floatingTexts;

    int coins;

    FallenKing boss;
    bool bossActive = false;

    std::uint64_t lastBossHitId = 0;

    void ProcessBossAttack(
        Player& player,
        const Dungeon& dungeon
    );

    void UpdateBoss(
        float deltaTime,
        Player& player,
        const Dungeon& dungeon
    );

    void SpawnBossGuards(
        const Dungeon& dungeon,
        const Player& player
    );

    void Spawn(
        EnemyType type,
        Vector2 position,
        const Dungeon& dungeon
    );

    void ProcessPlayerAttack(
        Player& player,
        const Dungeon& dungeon
    );

    void AddFloatingText(
        Vector2 position,
        int amount,
        Color color,
        bool reward = false
    );

    void UpdateFloatingTexts(float deltaTime);
};
