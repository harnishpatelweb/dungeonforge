
#include "Game.h"
#include "Config.h"
#include "Theme.h"
#include "raylib.h"

namespace
{
    void DrawCenteredText(const char* text, int y,
                          int fontSize, Color color)
    {
        int width = MeasureText(text, fontSize);

        DrawText(
            text,
            (Config::SCREEN_WIDTH - width) / 2,
            y,
            fontSize,
            color
        );
    }
}

Game::Game()
    : state(GameState::MAIN_MENU),
      elapsedTime(0.0f)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);

    InitWindow(
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        Config::WINDOW_TITLE
    );

    SetTargetFPS(Config::TARGET_FPS);

    // Escape will be handled by our game states.
    SetExitKey(KEY_NULL);
}

Game::~Game()
{
    CloseWindow();
}

void Game::Run()
{
    while (!WindowShouldClose() && state != GameState::EXIT)
    {
        float deltaTime = GetFrameTime();

        Update(deltaTime);
        Render();
    }
}

void Game::Update(float deltaTime)
{
    elapsedTime += deltaTime;

    switch (state)
    {
        case GameState::MAIN_MENU:
            if (IsKeyPressed(KEY_ENTER))
            {
                state = GameState::PLAYING;
            }
            else if (IsKeyPressed(KEY_ESCAPE))
            {
                state = GameState::EXIT;
            }
            break;

        case GameState::PLAYING:
            if (IsKeyPressed(KEY_ESCAPE))
            {
                state = GameState::PAUSED;
            }
            break;

        case GameState::PAUSED:
            if (IsKeyPressed(KEY_ESCAPE) ||
                IsKeyPressed(KEY_ENTER))
            {
                state = GameState::PLAYING;
            }
            else if (IsKeyPressed(KEY_M))
            {
                state = GameState::MAIN_MENU;
            }
            break;

        default:
            break;
    }
}

void Game::Render() const
{
    BeginDrawing();

    ClearBackground(Theme::BACKGROUND);

    switch (state)
    {
        case GameState::MAIN_MENU:
            RenderMainMenu();
            break;

        case GameState::PLAYING:
            RenderGameplay();
            break;

        case GameState::PAUSED:
            RenderGameplay();
            RenderPaused();
            break;

        default:
            break;
    }

    DrawText(
        TextFormat("DUNGEONFORGE | v%s", Config::VERSION),
        40,
        Config::SCREEN_HEIGHT - 40,
        16,
        Theme::TEXT_MUTED
    );

    DrawFPS(Config::SCREEN_WIDTH - 110, 25);

    EndDrawing();
}

void Game::RenderMainMenu() const
{
    DrawRectangleGradientV(
        0,
        0,
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        Theme::SURFACE,
        Theme::BACKGROUND
    );

    DrawRectangleLinesEx(
        Rectangle{30, 30, 1220, 660},
        2.0f,
        Theme::GOLD_DARK
    );

    DrawCenteredText(
        "DUNGEONFORGE",
        230,
        72,
        Theme::ACCENT_GOLD
    );

    DrawCenteredText(
        "DESCEND INTO THE UNKNOWN",
        320,
        22,
        Theme::TEXT_SECONDARY
    );

    DrawRectangle(
        Config::SCREEN_WIDTH / 2 - 150,
        370,
        300,
        2,
        Theme::GOLD_DARK
    );

    DrawCenteredText(
        "PRESS ENTER TO BEGIN",
        430,
        24,
        Theme::GOLD_LIGHT
    );

    DrawCenteredText(
        "ESC TO EXIT",
        480,
        16,
        Theme::TEXT_MUTED
    );
}

void Game::RenderGameplay() const
{
    DrawRectangle(
        0, 0,
        Config::SCREEN_WIDTH, 80,
        Theme::SURFACE
    );

    DrawText(
        "DUNGEONFORGE",
        30,
        28,
        24,
        Theme::ACCENT_GOLD
    );

    DrawText(
        "LEVEL 01",
        Config::SCREEN_WIDTH - 260,
        30,
        20,
        Theme::TEXT_SECONDARY
    );

    DrawRectangle(
        40, 110,
        Config::SCREEN_WIDTH - 80,
        Config::SCREEN_HEIGHT - 180,
        Theme::FLOOR
    );

    DrawRectangleLinesEx(
        Rectangle{40, 110, 1200, 540},
        3.0f,
        Theme::STONE
    );

    DrawCenteredText(
        "DUNGEON LEVEL 01",
        290,
        36,
        Theme::ACCENT_GOLD
    );

    DrawCenteredText(
        "Gameplay foundation initialized",
        350,
        20,
        Theme::TEXT_SECONDARY
    );

    DrawCenteredText(
        "ESC TO PAUSE",
        400,
        16,
        Theme::TEXT_MUTED
    );
}

void Game::RenderPaused() const
{
    DrawRectangle(
        0, 0,
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        Fade(BLACK, 0.75f)
    );

    Rectangle panel = {
        Config::SCREEN_WIDTH / 2.0f - 230,
        Config::SCREEN_HEIGHT / 2.0f - 150,
        460,
        300
    };

    DrawRectangleRec(panel, Theme::PANEL);

    DrawRectangleLinesEx(
        panel,
        2.0f,
        Theme::ACCENT_GOLD
    );

    DrawCenteredText(
        "GAME PAUSED",
        250,
        40,
        Theme::ACCENT_GOLD
    );

    DrawCenteredText(
        "ENTER / ESC - Resume",
        340,
        22,
        Theme::TEXT_PRIMARY
    );

    DrawCenteredText(
        "M - Main Menu",
        390,
        22,
        Theme::TEXT_SECONDARY
    );
}
