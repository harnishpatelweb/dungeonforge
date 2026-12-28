#include "VisualEffects.h"
#include "Config.h"

#include <algorithm>
#include <cmath>

namespace
{
    bool shakeEnabled = true;

    float shakeStrength = 0.0f;
    float shakeTimer = 0.0f;
    float shakeDuration = 0.0f;

    float animationTime = 0.0f;

    constexpr float TRANSITION_DURATION = 0.65f;

    float transitionTimer = 0.0f;
}

namespace VisualEffects
{
    void Reset()
    {
        shakeStrength = 0;
        shakeTimer = 0;
        shakeDuration = 0;
        animationTime = 0;
        transitionTimer = 0;
    }

    void Update(float deltaTime)
    {
        deltaTime = std::clamp(
            deltaTime, 0.0f, 0.05f
        );

        animationTime += deltaTime;

        shakeTimer = std::max(
            0.0f,
            shakeTimer - deltaTime
        );

        transitionTimer = std::max(
            0.0f,
            transitionTimer - deltaTime
        );
    }

    void Shake(float strength, float duration)
    {
        if (!shakeEnabled ||
            strength <= 0 ||
            duration <= 0)
        {
            return;
        }

        if (shakeTimer > 0 &&
            strength < shakeStrength *
                shakeTimer / shakeDuration)
        {
            return;
        }

        shakeStrength = std::min(
            strength, 12.0f
        );

        shakeDuration = duration;
        shakeTimer = duration;
    }

    void SetShakeEnabled(bool enabled)
    {
        shakeEnabled = enabled;

        if (!enabled)
        {
            shakeTimer = 0;
            shakeStrength = 0;
        }
    }

    bool IsShakeEnabled()
    {
        return shakeEnabled;
    }

    Camera2D GetCamera()
    {
        Camera2D camera{};

        camera.zoom = 1.0f;

        if (!shakeEnabled ||
            shakeTimer <= 0 ||
            shakeDuration <= 0)
        {
            return camera;
        }

        float fade =
            shakeTimer / shakeDuration;

        float strength =
            shakeStrength * fade * fade;

        camera.offset = Vector2{
            std::sin(
                animationTime * 85.0f
            ) * strength,

            std::cos(
                animationTime * 103.0f
            ) * strength * 0.65f
        };

        return camera;
    }

    void StartTransition()
    {
        transitionTimer =
            TRANSITION_DURATION;
    }

    void DrawTransition()
    {
        if (transitionTimer <= 0)
            return;

        float progress = std::clamp(
            transitionTimer /
                TRANSITION_DURATION,
            0.0f, 1.0f
        );

        DrawRectangle(
            0, 0,
            Config::SCREEN_WIDTH,
            Config::SCREEN_HEIGHT,
            Fade(
                BLACK,
                progress * progress
            )
        );
    }
}
