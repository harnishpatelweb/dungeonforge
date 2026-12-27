#pragma once

#include "raylib.h"

namespace UI
{
    void DrawCenteredText(
        const char* text,
        float centerX,
        float y,
        int fontSize,
        Color color
    );

    void DrawHeading(
        const char* text,
        float centerX,
        float y,
        float fontSize,
        Color color
    );

    void DrawDecorativeLine(
        float centerX,
        float y,
        float width
    );

    void DrawPanel(
        Rectangle bounds,
        float opacity = 1.0f
    );

    bool Button(
        Rectangle bounds,
        const char* label,
        bool selected = false
    );
}
