#pragma once

#include "raylib.h"

#include <algorithm>
#include <cmath>

namespace InputMath
{
    inline Rectangle FitViewport(
        float width,
        float height,
        float gameWidth,
        float gameHeight)
    {
        width = std::max(1.0f, width);
        height = std::max(1.0f, height);

        float scale = std::min(
            width / gameWidth,
            height / gameHeight
        );

        float fittedWidth = gameWidth * scale;
        float fittedHeight = gameHeight * scale;

        return Rectangle{
            (width - fittedWidth) / 2.0f,
            (height - fittedHeight) / 2.0f,
            fittedWidth,
            fittedHeight
        };
    }

    inline Vector2 ScreenToGame(
        Vector2 point,
        Rectangle viewport,
        float scale)
    {
        if (scale <= 0.0f)
            return Vector2{0, 0};

        return Vector2{
            (point.x - viewport.x) / scale,
            (point.y - viewport.y) / scale
        };
    }

    inline float Length(Vector2 value)
    {
        return std::sqrt(
            value.x * value.x +
            value.y * value.y
        );
    }

    inline Vector2 Normalize(Vector2 value)
    {
        float length = Length(value);

        if (length > 1.0f)
        {
            value.x /= length;
            value.y /= length;
        }

        return value;
    }

    inline Vector2 JoystickMovement(
        Vector2 point,
        Vector2 center,
        float radius,
        float deadZone)
    {
        Vector2 offset{
            point.x - center.x,
            point.y - center.y
        };

        float distance = Length(offset);

        if (distance <= deadZone ||
            radius <= deadZone)
        {
            return Vector2{0, 0};
        }

        float magnitude = std::clamp(
            (distance - deadZone) /
                (radius - deadZone),
            0.0f, 1.0f
        );

        return Vector2{
            offset.x / distance * magnitude,
            offset.y / distance * magnitude
        };
    }
}
