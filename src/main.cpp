
#include "raylib.h"

int main()
{
    constexpr int screenWidth = 1280;
    constexpr int screenHeight = 720;

    const Color background = {15, 17, 23, 255};
    const Color gold = {218, 178, 104, 255};
    const Color muted = {145, 150, 165, 255};

    InitWindow(screenWidth, screenHeight, "DungeonForge");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(background);

        const char* title = "DUNGEONFORGE";
        const char* subtitle = "A 2D Dungeon Adventure";
        const char* status = "Engine initialized successfully";

        DrawRectangleLinesEx(
            Rectangle{30, 30, 1220, 660},
            2.0f,
            gold
        );

        DrawText(
            title,
            (screenWidth - MeasureText(title, 64)) / 2,
            270,
            64,
            gold
        );

        DrawText(
            subtitle,
            (screenWidth - MeasureText(subtitle, 24)) / 2,
            355,
            24,
            muted
        );

        DrawText(
            status,
            (screenWidth - MeasureText(status, 18)) / 2,
            440,
            18,
            DARKGREEN
        );

        DrawText("DEVELOPMENT BUILD | v0.1.0",
                 50, 650, 16, muted);

        DrawFPS(1150, 50);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
