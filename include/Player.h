#pragma once

#include "raylib.h"
#include "Equipment.h"
#include <cstdint>

class Dungeon;

enum class Direction
{
    DOWN,
    UP,
    LEFT,
    RIGHT
};

class Player
{
public:
    Player();

    void Reset(Vector2 spawnPosition);
    void Update(float deltaTime, const Dungeon& dungeon);
    void Draw() const;

    void TakeDamage(int amount);
    void Heal(int amount);
    void SetHealth(int amount);
    void SetOnIce(bool enabled);

    void ApplyEquipment(const Equipment& equipment);
    const Equipment& GetEquipment() const;
    int GetAttackDamage() const;
    int GetDamageReduction() const;
    float GetMovementSpeed() const;

    Vector2 GetPosition() const;
    Rectangle GetBounds() const;
    Rectangle GetAttackBounds() const;

    int GetHealth() const;
    int GetMaxHealth() const;

    bool IsAlive() const;
    bool IsAttacking() const;
    bool IsInvulnerable() const;

    std::uint64_t GetAttackId() const;

private:
    Vector2 position;
    Vector2 iceVelocity{0.0f, 0.0f};
    bool onIce = false;
    Direction direction;

    Equipment equipment;
    float speed;
    float animationTime;
    float attackTimer;
    float attackCooldown;
    float damageFlashTimer;
    float invulnerabilityTimer;

    int health;
    int maxHealth;

    bool moving;

    std::uint64_t attackId;

    void UpdateMovement(
        float deltaTime,
        const Dungeon& dungeon
    );

    void UpdateAttack(float deltaTime);

    void DrawShadow() const;
    void DrawCharacter() const;
    void DrawSword() const;
    void DrawAttackEffect() const;
};
