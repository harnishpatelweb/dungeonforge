#pragma once

#include "BossRules.h"
#include "raylib.h"
#include <vector>

class Dungeon;
class Player;

enum class BossState
{
    PURSUING,
    WINDUP,
    RECOVERING,
    DEFEATED
};

class FallenKing
{
public:
    FallenKing();

    void Reset(Vector2 spawn);

    void Update(
        float deltaTime,
        const Dungeon& dungeon,
        Player& player
    );

    void Draw() const;
    void DrawHealthBar() const;

    void TakeDamage(int amount);

    bool IsAlive() const;
    int GetHealth() const;
    int GetMaxHealth() const;
    int GetCoinReward() const;

    Vector2 GetPosition() const;
    Rectangle GetBounds() const;

    BossRules::Phase GetPhase() const;

    bool ConsumeSummonRequest();

private:
    Vector2 position{640, 350};

    int health = BossRules::MAX_HEALTH;

    BossState state = BossState::PURSUING;

    float timer = 0;
    float animationTime = 0;
    float damageFlash = 0;
    float impactTimer = 0;

    float attackRadius = 85;
    int attackDamage = 18;

    bool summonedWrath = false;
    bool summonedFinal = false;

    int pendingSummons = 0;

    float pathTimer = 0;
    std::vector<Vector2> path;

    void RebuildPath(
        Vector2 target,
        const Dungeon& dungeon
    );

    void MoveToward(
        Vector2 target,
        float deltaTime,
        const Dungeon& dungeon
    );

    void DrawCharacter() const;
    void DrawAttackWarning() const;
};
