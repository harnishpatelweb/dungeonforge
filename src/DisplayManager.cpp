#include "DisplayManager.h"
#include "Config.h"
#include "InputMath.h"

#include <algorithm>

namespace
{
    RenderTexture2D target{};

    float scale = 1.0f;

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

    void Update()
    {
        if (IsKeyPressed(KEY_F11))
        {
            ToggleFullscreen();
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
