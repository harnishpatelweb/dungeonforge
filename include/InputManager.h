#pragma once

#include "raylib.h"

namespace InputManager
{
    void Update();
    void DrawTouchControls();

    void SetTouchControls(bool enabled);
    bool TouchControlsEnabled();

    Vector2 Movement();

    bool AttackPressed();
    bool InteractPressed();
    bool PausePressed();
}
