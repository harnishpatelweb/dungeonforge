#pragma once

#include "raylib.h"

namespace VisualEffects
{
    void Reset();
    void Update(float deltaTime);

    void Shake(float strength, float duration);

    void SetShakeEnabled(bool enabled);
    bool IsShakeEnabled();

    Camera2D GetCamera();

    void StartTransition();
    void DrawTransition();
}
