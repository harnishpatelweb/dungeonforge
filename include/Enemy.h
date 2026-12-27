#pragma once

#include "raylib.h"

#include <vector>

class Dungeon;
class Player;

enum class EnemyType
{
    SLIME,
    SKELETON,
    WRAITH
};

enum class EnemyState
{
    IDLE,
    CHASING,
    ATTACKING,
    DEFEATED
};

class Enemy
{
public:
    Enemy(EnemyType type, Vector2 spawnPosition);

    void Update(
        float deltaTime,
        const Dungeon& dungeon,
        Player& player
    );

    void Draw() const;

    void TakeDamage(int amount);

    bool IsAlive() const;
    bool IsFinished() const;

    int GetHealth() const;
    int GetMaxHealth() const;
    int GetCoinReward() const;

    Vector2 GetPosition() const;
    Rectangle GetBounds() const;

private:
    EnemyType type;
    EnemyState state;

    Vector2 position;

    int health;
    int maxHealth;
    int damage;
    int coinReward;

    float speed;
    float attackRange;
    float detectionRange;

    float animationTime;
    float attackCooldown;
    float attackTimer;
    float damageFlashTimer;
    float deathTimer;

    float pathTimer;
    std::vector<Vector2> path;

    void ConfigureStats();

    void MoveToward(
        Vector2 target,
        float deltaTime,
        const Dungeon& dungeon
    );

    void RebuildPath(
        Vector2 target,
        const Dungeon& dungeon
    );

    void DrawSlime() const;
    void DrawSkeleton() const;
    void DrawWraith() const;

    void DrawHealthBar() const;
    void DrawDefeatEffect() const;
};
