#pragma once

#include "Enemy.h"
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

private:
    std::vector<Enemy> enemies;
    std::vector<std::uint64_t> lastHitIds;
    std::vector<FloatingText> floatingTexts;

    int coins;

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
