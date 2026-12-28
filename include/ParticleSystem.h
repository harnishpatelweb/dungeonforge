#pragma once

#include "raylib.h"

namespace ParticleSystem
{
    void Reset();
    void Update(float deltaTime);
    void Draw();

    void Burst(
        Vector2 position,
        Color color,
        int count,
        float speed,
        float lifetime,
        float size
    );

    void SwordHit(Vector2 position);
    void EnemyDefeat(Vector2 position);
    void PlayerHurt(Vector2 position);
    void GoldCollected(Vector2 position);
    void Healing(Vector2 position);
    void KeyCollected(Vector2 position);
    void BossHit(Vector2 position);
    void BossDefeat(Vector2 position);
    void BossImpact(Vector2 position);
}
