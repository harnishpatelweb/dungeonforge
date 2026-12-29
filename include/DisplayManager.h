#pragma once

#include "raylib.h"

namespace DisplayManager
{
    void Initialize();
    void Shutdown();

    void Update();

    void RequestFullscreenToggle();
    bool IsTransitioning();

    void BeginFrame();
    void EndFrame();

    float GetScale();
    Rectangle GetViewport();

    Vector2 ScreenToGame(Vector2 point);
}
