#include "ParticleSystem.h"
#include "VisualEffects.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace
{
    constexpr int MAX_PARTICLES = 800;
    constexpr float PI_VALUE = 3.14159265f;

    struct Particle
    {
        Vector2 position;
        Vector2 velocity;

        Color color;

        float lifetime;
        float maxLifetime;
        float size;
        float rotation;
    };

    std::vector<Particle> particles;

    float Random(float minimum, float maximum)
    {
        float value =
            GetRandomValue(0, 10000) / 10000.0f;

        return minimum +
            value * (maximum - minimum);
    }
}

namespace ParticleSystem
{
    void Reset()
    {
        particles.clear();
        particles.reserve(MAX_PARTICLES);
    }

    void Burst(
        Vector2 position,
        Color color,
        int count,
        float speed,
        float lifetime,
        float size)
    {
        for (int i = 0; i < count; ++i)
        {
            if (particles.size() >= MAX_PARTICLES)
                break;

            float angle = Random(
                0, PI_VALUE * 2
            );

            float velocity = Random(
                speed * 0.35f, speed
            );

            float duration = Random(
                lifetime * 0.65f,
                lifetime
            );

            particles.push_back(
                Particle{
                    position,
                    Vector2{
                        std::cos(angle) * velocity,
                        std::sin(angle) * velocity
                    },
                    color,
                    duration,
                    duration,
                    Random(size * 0.4f, size),
                    Random(0, 360)
                }
            );
        }
    }

    void Update(float deltaTime)
    {
        deltaTime = std::clamp(
            deltaTime, 0.0f, 0.05f
        );

        for (Particle& particle : particles)
        {
            particle.lifetime -= deltaTime;

            particle.position.x +=
                particle.velocity.x * deltaTime;

            particle.position.y +=
                particle.velocity.y * deltaTime;

            float drag = std::max(
                0.0f,
                1.0f - deltaTime * 2.8f
            );

            particle.velocity.x *= drag;
            particle.velocity.y *= drag;

            particle.velocity.y +=
                35.0f * deltaTime;

            particle.rotation +=
                180.0f * deltaTime;
        }

        particles.erase(
            std::remove_if(
                particles.begin(),
                particles.end(),
                [](const Particle& particle)
                {
                    return particle.lifetime <= 0;
                }
            ),
            particles.end()
        );
    }

    void Draw()
    {
        for (const Particle& particle : particles)
        {
            float opacity = std::clamp(
                particle.lifetime /
                    particle.maxLifetime,
                0.0f, 1.0f
            );

            float size =
                particle.size *
                (0.4f + opacity * 0.6f);

            DrawCircleGradient(
                particle.position,
                size * 3.0f,
                Fade(
                    particle.color,
                    opacity * 0.16f
                ),
                BLANK
            );

            DrawPoly(
                particle.position,
                4,
                size,
                particle.rotation,
                Fade(
                    particle.color,
                    opacity
                )
            );

            DrawCircleV(
                particle.position,
                size * 0.35f,
                Fade(WHITE, opacity * 0.8f)
            );
        }
    }

    void SwordHit(Vector2 position)
    {
        VisualEffects::Shake(2.0f, 0.10f);

        Burst(
            position,
            Color{255, 215, 140, 255},
            14, 170, 0.40f, 3.5f
        );

        Burst(
            position,
            Color{235, 135, 55, 255},
            8, 110, 0.30f, 2.5f
        );
    }

    void EnemyDefeat(Vector2 position)
    {
        VisualEffects::Shake(3.0f, 0.14f);

        Burst(
            position,
            Color{190, 180, 165, 255},
            25, 150, 0.75f, 4
        );

        Burst(
            position,
            Color{218, 178, 104, 255},
            16, 100, 0.85f, 3
        );
    }

    void PlayerHurt(Vector2 position)
    {
        VisualEffects::Shake(5.0f, 0.20f);

        Burst(
            position,
            Color{220, 65, 75, 255},
            18, 140, 0.45f, 3.5f
        );
    }

    void GoldCollected(Vector2 position)
    {
        Burst(
            position,
            Color{255, 210, 90, 255},
            18, 85, 0.75f, 3
        );
    }

    void Healing(Vector2 position)
    {
        Burst(
            position,
            Color{100, 235, 155, 255},
            26, 95, 0.85f, 4
        );

        Burst(
            position,
            Color{210, 255, 225, 255},
            12, 65, 0.60f, 2
        );
    }

    void KeyCollected(Vector2 position)
    {
        Burst(
            position,
            Color{255, 220, 115, 255},
            35, 140, 1.0f, 4
        );
    }

    void BossHit(Vector2 position)
    {
        VisualEffects::Shake(4.0f, 0.14f);

        Burst(
            position,
            Color{190, 125, 255, 255},
            24, 185, 0.55f, 4
        );

        Burst(
            position,
            Color{255, 210, 120, 255},
            12, 140, 0.45f, 3
        );
    }

    void BossDefeat(Vector2 position)
    {
        VisualEffects::Shake(12.0f, 0.55f);

        Burst(
            position,
            Color{255, 205, 100, 255},
            85, 260, 1.6f, 6
        );

        Burst(
            position,
            Color{190, 100, 255, 255},
            45, 180, 1.2f, 4
        );

        Burst(
            position,
            Color{255, 245, 205, 255},
            35, 220, 1.0f, 3
        );
    }

    void BossImpact(Vector2 position)
    {
        VisualEffects::Shake(8.0f, 0.28f);

        Burst(
            position,
            Color{225, 75, 45, 255},
            32, 210, 0.60f, 4
        );

        Burst(
            position,
            Color{255, 160, 75, 255},
            20, 170, 0.50f, 3
        );
    }
}
