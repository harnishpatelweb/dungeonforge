#include "InputManager.h"

#include <cmath>

namespace InputManager
{
    Vector2 Movement()
    {
        Vector2 movement{0.0f, 0.0f};

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
            movement.y -= 1.0f;

        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
            movement.y += 1.0f;

        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
            movement.x -= 1.0f;

        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
            movement.x += 1.0f;

        float length = std::sqrt(
            movement.x * movement.x +
            movement.y * movement.y
        );

        if (length > 1.0f)
        {
            movement.x /= length;
            movement.y /= length;
        }

        return movement;
    }

    bool AttackPressed()
    {
        return IsKeyPressed(KEY_SPACE);
    }

    bool InteractPressed()
    {
        return IsKeyPressed(KEY_E);
    }

    bool PausePressed()
    {
        return IsKeyPressed(KEY_ESCAPE);
    }
}
