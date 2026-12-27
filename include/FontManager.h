#pragma once

#include "raylib.h"

namespace FontManager
{
    void Load();
    void Unload();

    Font Title();
    Font Body();
    Font Bold();

    void Draw(
        const char* text,
        float x,
        float y,
        float size,
        Color color
    );

    void DrawCentered(
        const char* text,
        float centerX,
        float y,
        float size,
        Color color,
        bool heading = false
    );

    float Measure(
        const char* text,
        float size
    );
}
