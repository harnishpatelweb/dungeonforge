#include "DisplayManager.h"
#include "Config.h"
#include "InputMath.h"

#include <algorithm>

namespace
{
    RenderTexture2D target{};

    float scale = 1.0f;

    enum class DisplayTransition
    {
        IDLE,
        FADE_OUT,
        STABILIZE,
        FADE_IN
    };

    DisplayTransition transition =
        DisplayTransition::IDLE;

    float transitionTime = 0.0f;
    float fadeAlpha = 0.0f;

    constexpr float FADE_OUT_TIME = 0.12f;
    constexpr float STABILIZE_TIME = 0.15f;
    constexpr float FADE_IN_TIME = 0.18f;

    Rectangle viewport{
        0, 0,
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT
    };

    void UpdateViewport()
    {
        float width = static_cast<float>(
            std::max(1, GetScreenWidth())
        );

        float height = static_cast<float>(
            std::max(1, GetScreenHeight())
        );

        viewport = InputMath::FitViewport(
            width,
            height,
            Config::SCREEN_WIDTH,
            Config::SCREEN_HEIGHT
        );

        scale =
            viewport.width / Config::SCREEN_WIDTH;

        SetMouseOffset(
            -static_cast<int>(viewport.x),
            -static_cast<int>(viewport.y)
        );

        SetMouseScale(
            1.0f / scale,
            1.0f / scale
        );
    }
}

namespace DisplayManager
{
    void Initialize()
    {
        target = LoadRenderTexture(
            Config::SCREEN_WIDTH,
            Config::SCREEN_HEIGHT
        );

        SetTextureFilter(
            target.texture,
            TEXTURE_FILTER_BILINEAR
        );

        UpdateViewport();
    }

    void Shutdown()
    {
        UnloadRenderTexture(target);

        SetMouseOffset(0, 0);
        SetMouseScale(1, 1);
    }

    void RequestFullscreenToggle()
    {
        if (transition != DisplayTransition::IDLE)
            return;

        transition = DisplayTransition::FADE_OUT;
        transitionTime = 0.0f;
        fadeAlpha = 0.0f;
    }

    bool IsTransitioning()
    {
        return transition != DisplayTransition::IDLE;
    }

    void Update()
    {
        if (IsKeyPressed(KEY_F11))
        {
            RequestFullscreenToggle();
        }

        float dt = std::clamp(
            GetFrameTime(), 0.0f, 0.05f
        );

        transitionTime += dt;

        switch (transition)
        {
            case DisplayTransition::IDLE:
                transitionTime = 0.0f;
                fadeAlpha = 0.0f;
                break;

            case DisplayTransition::FADE_OUT:
                fadeAlpha = std::clamp(
                    transitionTime / FADE_OUT_TIME,
                    0.0f, 1.0f
                );

                if (transitionTime >= FADE_OUT_TIME)
                {
                    fadeAlpha = 1.0f;

                    ToggleFullscreen();

                    transition =
                        DisplayTransition::STABILIZE;

                    transitionTime = 0.0f;
                }
                break;

            case DisplayTransition::STABILIZE:
                fadeAlpha = 1.0f;

                if (transitionTime >= STABILIZE_TIME)
                {
                    transition =
                        DisplayTransition::FADE_IN;

                    transitionTime = 0.0f;
                }
                break;

            case DisplayTransition::FADE_IN:
                fadeAlpha = 1.0f - std::clamp(
                    transitionTime / FADE_IN_TIME,
                    0.0f, 1.0f
                );

                if (transitionTime >= FADE_IN_TIME)
                {
                    transition =
                        DisplayTransition::IDLE;

                    transitionTime = 0.0f;
                    fadeAlpha = 0.0f;
                }
                break;
        }

        UpdateViewport();
    }

    void BeginFrame()
    {
        BeginDrawing();
        BeginTextureMode(target);

        ClearBackground(BLACK);
    }

    void EndFrame()
    {
        EndTextureMode();

        ClearBackground(BLACK);

        DrawTexturePro(
            target.texture,

            Rectangle{
                0, 0,
                static_cast<float>(
                    Config::SCREEN_WIDTH
                ),
                -static_cast<float>(
                    Config::SCREEN_HEIGHT
                )
            },

            viewport,
            Vector2{0, 0},
            0.0f,
            WHITE
        );

        if (fadeAlpha > 0.0f)
        {
            DrawRectangle(
                0, 0,
                GetScreenWidth(),
                GetScreenHeight(),
                Fade(BLACK, fadeAlpha)
            );
        }

        EndDrawing();
    }

    float GetScale()
    {
        return scale;
    }

    Rectangle GetViewport()
    {
        return viewport;
    }

    Vector2 ScreenToGame(Vector2 point)
    {
        return InputMath::ScreenToGame(
            point, viewport, scale
        );
    }
}
