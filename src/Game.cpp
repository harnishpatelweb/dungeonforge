#include "LevelSelector.h"
#include "InputManager.h"
#include "Game.h"
#include "Config.h"
#include "Theme.h"
#include "UI.h"
#include "MenuBackground.h"
#include "FontManager.h"
#include "raylib.h"

namespace
{
    constexpr float CENTER_X =
        Config::SCREEN_WIDTH / 2.0f;

    constexpr int MENU_COUNT = 4;
    constexpr int PAUSE_COUNT = 5;
    constexpr int SETTINGS_COUNT = 3;

    const char* MENU_LABELS[MENU_COUNT] = {
        "Play Game",
        "Controls",
        "Settings",
        "Exit Game"
    };

    const char* PAUSE_LABELS[PAUSE_COUNT] = {
        "Resume Game",
        "Restart Level",
        "New Adventure",
        "Main Menu",
        "Exit Game"
    };

    Rectangle MenuButton(int index)
    {
        return Rectangle{
            CENTER_X - 165.0f,
            300.0f + index * 68.0f,
            330.0f,
            54.0f
        };
    }

    Rectangle PauseButton(int index)
    {
        return Rectangle{
            CENTER_X - 180.0f,
            255.0f + index * 65.0f,
            360.0f,
            52.0f
        };
    }

    Rectangle ConfirmButton(int index)
    {
        return Rectangle{
            385.0f + index * 265.0f,
            480.0f,
            245.0f,
            52.0f
        };
    }

    Rectangle BackButton()
    {
        return Rectangle{
            CENTER_X - 130.0f,
            590.0f,
            260.0f,
            50.0f
        };
    }

    Rectangle SettingsButton(int index)
    {
        if (index == 2)
        {
            return BackButton();
        }

        return Rectangle{
            CENTER_X + 70.0f,
            290.0f + index * 85.0f,
            150.0f,
            46.0f
        };
    }

    bool Hovered(Rectangle bounds)
    {
        return CheckCollisionPointRec(
            GetMousePosition(), bounds
        );
    }

    bool Clicked(Rectangle bounds)
    {
        return Hovered(bounds) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    }

    bool MouseMoved()
    {
        Vector2 delta = GetMouseDelta();

        return delta.x != 0.0f ||
               delta.y != 0.0f;
    }

    void CenterText(
        const char* text,
        float y,
        int size,
        Color color)
    {
        UI::DrawCenteredText(
            text, CENTER_X, y, size, color
        );
    }

    void Heading(
        const char* text,
        float y,
        float size)
    {
        UI::DrawHeading(
            text,
            CENTER_X,
            y,
            size,
            Theme::ACCENT_GOLD
        );
    }

    void DrawScreenFrame()
    {
        DrawRectangleLinesEx(
            Rectangle{24, 24, 1232, 672},
            1.0f,
            Fade(Theme::GOLD_DARK, 0.65f)
        );

        DrawRectangleLinesEx(
            Rectangle{31, 31, 1218, 658},
            1.0f,
            Fade(Theme::GOLD_DARK, 0.2f)
        );

        const Vector2 corners[] = {
            {24, 24},
            {1256, 24},
            {24, 696},
            {1256, 696}
        };

        for (const Vector2& corner : corners)
        {
            DrawPoly(
                corner,
                4,
                6.0f,
                0.0f,
                Theme::ACCENT_GOLD
            );
        }
    }
}

Game::Game()
    : state(GameState::MAIN_MENU),
      gameplay(),
      elapsedTime(0.0f),
      backgroundTime(0.0f),
      selectedMenuItem(0),
      selectedPauseItem(0),
      selectedSettingsItem(0),
      showFPS(false),
      animatedBackground(true)
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);

    InitWindow(
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        Config::WINDOW_TITLE
    );

    SetTargetFPS(Config::TARGET_FPS);
    SetExitKey(KEY_NULL);

    FontManager::Load();
}

Game::~Game()
{
    FontManager::Unload();
    CloseWindow();
}

void Game::Run()
{
    while (!WindowShouldClose() &&
           state != GameState::EXIT)
    {
        Update(GetFrameTime());

        if (state != GameState::EXIT)
        {
            Render();
        }
    }
}

void Game::Update(float deltaTime)
{
    elapsedTime += deltaTime;

    if (animatedBackground)
    {
        backgroundTime += deltaTime;
    }

    if (IsKeyPressed(KEY_F3))
    {
        showFPS = !showFPS;
    }

    switch (state)
    {
        case GameState::MAIN_MENU:
            UpdateMainMenu();
            break;

        case GameState::PLAYING:
            if (gameplay.IsVictory())
            {
                gameplay.Update(deltaTime);

                if (gameplay.VictoryMenuRequested())
                {
                    selectedMenuItem = 0;
                    state = GameState::MAIN_MENU;
                }

                break;
            }

            if (LevelSelector::IsOpen() &&
                InputManager::PausePressed())
            {
                LevelSelector::Reset();
                break;
            }

            if (InputManager::PausePressed())
            {
                selectedPauseItem = 0;
                state = GameState::PAUSED;
            }
            else
            {
                gameplay.Update(deltaTime);

                if (!gameplay.IsPlayerAlive())
                {
                    state = GameState::GAME_OVER;
                }
            }
            break;

        case GameState::PAUSED:
            UpdatePaused();
            break;

        case GameState::CONFIRM_NEW_ADVENTURE:
            UpdateNewAdventure();
            break;

        case GameState::CONTROLS:
            if (IsKeyPressed(KEY_ESCAPE) ||
                IsKeyPressed(KEY_ENTER) ||
                Clicked(BackButton()))
            {
                state = GameState::MAIN_MENU;
            }
            break;

        case GameState::SETTINGS:
            UpdateSettings();
            break;

        case GameState::GAME_OVER:
        {
            Rectangle retryButton{
                460, 350, 360, 52
            };

            Rectangle menuButton{
                460, 440, 360, 52
            };

            if (Clicked(retryButton) ||
                IsKeyPressed(KEY_ENTER))
            {
                gameplay.RestartLevel();
                state = GameState::PLAYING;
            }
            else if (Clicked(menuButton) ||
                     IsKeyPressed(KEY_ESCAPE))
            {
                selectedMenuItem = 0;
                state = GameState::MAIN_MENU;
            }

            break;
        }


        default:
            break;
    }
}

void Game::UpdateMainMenu()
{
    if (MouseMoved())
    {
        for (int i = 0; i < MENU_COUNT; ++i)
        {
            if (Hovered(MenuButton(i)))
            {
                selectedMenuItem = i;
            }
        }
    }

    if (IsKeyPressed(KEY_DOWN) ||
        IsKeyPressed(KEY_S))
    {
        selectedMenuItem =
            (selectedMenuItem + 1) % MENU_COUNT;
    }

    if (IsKeyPressed(KEY_UP) ||
        IsKeyPressed(KEY_W))
    {
        selectedMenuItem =
            (selectedMenuItem + MENU_COUNT - 1)
            % MENU_COUNT;
    }

    for (int i = 0; i < MENU_COUNT; ++i)
    {
        if (Clicked(MenuButton(i)))
        {
            selectedMenuItem = i;
            ActivateMenuItem(i);
            return;
        }
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        ActivateMenuItem(selectedMenuItem);
    }
    else if (IsKeyPressed(KEY_ESCAPE))
    {
        state = GameState::EXIT;
    }
}

void Game::ActivateMenuItem(int index)
{
    switch (index)
    {
        case 0:
            gameplay.Reset();
            state = GameState::PLAYING;
            break;

        case 1:
            state = GameState::CONTROLS;
            break;

        case 2:
            selectedSettingsItem = 0;
            state = GameState::SETTINGS;
            break;

        case 3:
            state = GameState::EXIT;
            break;

        default:
            break;
    }
}

void Game::UpdatePaused()
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        state = GameState::PLAYING;
        return;
    }

    if (IsKeyPressed(KEY_M))
    {
        state = GameState::MAIN_MENU;
        selectedMenuItem = 0;
        return;
    }

    if (MouseMoved())
    {
        for (int i = 0; i < PAUSE_COUNT; ++i)
        {
            if (Hovered(PauseButton(i)))
            {
                selectedPauseItem = i;
            }
        }
    }

    if (IsKeyPressed(KEY_DOWN) ||
        IsKeyPressed(KEY_S))
    {
        selectedPauseItem =
            (selectedPauseItem + 1) % PAUSE_COUNT;
    }

    if (IsKeyPressed(KEY_UP) ||
        IsKeyPressed(KEY_W))
    {
        selectedPauseItem =
            (selectedPauseItem + PAUSE_COUNT - 1)
            % PAUSE_COUNT;
    }

    for (int i = 0; i < PAUSE_COUNT; ++i)
    {
        if (Clicked(PauseButton(i)))
        {
            selectedPauseItem = i;
            ActivatePauseItem(i);
            return;
        }
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        ActivatePauseItem(selectedPauseItem);
    }
}

void Game::ActivatePauseItem(int index)
{
    switch (index)
    {
        case 0:
            state = GameState::PLAYING;
            break;

        case 1:
            gameplay.RestartLevel();
            state = GameState::PLAYING;
            break;

        case 2:
            selectedConfirmItem = 0;
            state = GameState::CONFIRM_NEW_ADVENTURE;
            break;

        case 3:
            state = GameState::MAIN_MENU;
            selectedMenuItem = 0;
            break;

        case 4:
            state = GameState::EXIT;
            break;

        default:
            break;
    }
}

void Game::UpdateSettings()
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        state = GameState::MAIN_MENU;
        return;
    }

    if (MouseMoved())
    {
        for (int i = 0; i < SETTINGS_COUNT; ++i)
        {
            if (Hovered(SettingsButton(i)))
            {
                selectedSettingsItem = i;
            }
        }
    }

    if (IsKeyPressed(KEY_DOWN) ||
        IsKeyPressed(KEY_S))
    {
        selectedSettingsItem =
            (selectedSettingsItem + 1)
            % SETTINGS_COUNT;
    }

    if (IsKeyPressed(KEY_UP) ||
        IsKeyPressed(KEY_W))
    {
        selectedSettingsItem =
            (selectedSettingsItem + SETTINGS_COUNT - 1)
            % SETTINGS_COUNT;
    }

    for (int i = 0; i < SETTINGS_COUNT; ++i)
    {
        if (Clicked(SettingsButton(i)))
        {
            selectedSettingsItem = i;
            ActivateSettingsItem(i);
            return;
        }
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        ActivateSettingsItem(selectedSettingsItem);
    }
}

void Game::ActivateSettingsItem(int index)
{
    switch (index)
    {
        case 0:
            showFPS = !showFPS;
            break;

        case 1:
            animatedBackground = !animatedBackground;
            break;

        case 2:
            state = GameState::MAIN_MENU;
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

        case GameState::CONFIRM_NEW_ADVENTURE:
            RenderGameplay();
            RenderNewAdventure();
            break;

        case GameState::CONTROLS:
            RenderControls();
            break;

        case GameState::SETTINGS:
            RenderSettings();
            break;

        case GameState::GAME_OVER:
        {
            RenderGameplay();

            DrawRectangle(
                0, 0,
                Config::SCREEN_WIDTH,
                Config::SCREEN_HEIGHT,
                Fade(BLACK, 0.86f)
            );

            UI::DrawPanel(
                Rectangle{330, 80, 620, 560},
                0.98f
            );

            Heading(
                "GAME OVER",
                120, 48.0f
            );

            CenterText(
                "Your journey is not over yet.",
                190, 22,
                Theme::TEXT_SECONDARY
            );

            UI::DrawDecorativeLine(
                CENTER_X, 235, 460
            );

            CenterText(
                TextFormat(
                    "CHAMBER %02d / %02d",
                    gameplay.GetCurrentLevel(),
                    Config::TOTAL_LEVELS
                ),
                265, 24,
                Theme::GOLD_LIGHT
            );

            Rectangle retryButton{
                460, 350, 360, 52
            };

            Rectangle menuButton{
                460, 440, 360, 52
            };

            UI::Button(
                retryButton,
                "Retry Chamber",
                !Hovered(menuButton)
            );

            CenterText(
                "Restart from your last checkpoint",
                411, 16,
                Theme::TEXT_SECONDARY
            );

            UI::Button(
                menuButton,
                "Main Menu",
                Hovered(menuButton)
            );

            CenterText(
                "Your unlocked chambers are preserved.",
                530, 18,
                Theme::SUCCESS
            );

            CenterText(
                "Enter to Retry | Esc for Main Menu",
                585, 16,
                Theme::TEXT_SECONDARY
            );

            break;
        }


        default:
            break;
    }

    if (showFPS)
    {
        DrawFPS(Config::SCREEN_WIDTH - 115, 5);
    }

    EndDrawing();
}

void Game::RenderMainMenu() const
{
    MenuBackground::Draw(backgroundTime);

    DrawScreenFrame();

    CenterText(
        "A  D A R K  F A N T A S Y  A D V E N T U R E",
        95, 17,
        Theme::TEXT_SECONDARY
    );

    Heading(
        "DUNGEONFORGE",
        132, 76.0f
    );

    CenterText(
        "DESCEND INTO THE UNKNOWN",
        230, 20,
        Theme::GOLD_LIGHT
    );

    UI::DrawDecorativeLine(
        CENTER_X, 270, 380
    );

    for (int i = 0; i < MENU_COUNT; ++i)
    {
        UI::Button(
            MenuButton(i),
            MENU_LABELS[i],
            selectedMenuItem == i
        );
    }

    CenterText(
        "Explore. Survive. Conquer.",
        595, 22,
        Theme::TEXT_SECONDARY
    );

    CenterText(
        "W / S or Arrow Keys to Navigate  |  Enter to Select",
        650, 16,
        Theme::TEXT_SECONDARY
    );

    FontManager::Draw(
        TextFormat("VERSION %s", Config::VERSION),
        45, 665, 14,
        Theme::TEXT_SECONDARY
    );

    const char* footer = "THE DUNGEON AWAITS";

    FontManager::Draw(
        footer,
        1235 - FontManager::Measure(footer, 14),
        665, 14,
        Theme::TEXT_SECONDARY
    );
}

void Game::RenderGameplay() const
{
    gameplay.Draw();
}

void Game::RenderPaused() const
{
    DrawRectangle(
        0, 0,
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        Fade(BLACK, 0.82f)
    );

    UI::DrawPanel(
        Rectangle{365, 65, 550, 590},
        0.98f
    );

    Heading(
        "GAME PAUSED",
        100, 44.0f
    );

    CenterText(
        "Even warriors need a moment of rest.",
        165, 19,
        Theme::TEXT_SECONDARY
    );

    UI::DrawDecorativeLine(
        CENTER_X, 210, 380
    );

    for (int i = 0; i < PAUSE_COUNT; ++i)
    {
        UI::Button(
            PauseButton(i),
            PAUSE_LABELS[i],
            selectedPauseItem == i
        );
    }

    CenterText(
        "ESC to Resume",
        610, 18,
        Theme::TEXT_SECONDARY
    );
}

void Game::RenderControls() const
{
    MenuBackground::Draw(backgroundTime);

    DrawScreenFrame();

    UI::DrawPanel(
        Rectangle{300, 65, 680, 605},
        0.96f
    );

    Heading(
        "CONTROLS",
        100, 52.0f
    );

    CenterText(
        "Master the art of survival",
        170, 20,
        Theme::TEXT_SECONDARY
    );

    UI::DrawDecorativeLine(
        CENTER_X, 210, 450
    );

    const char* actions[] = {
        "Move",
        "Attack",
        "Interact",
        "Pause / Resume",
        "Toggle FPS",
        "Menu Navigation"
    };

    const char* keys[] = {
        "WASD / Arrow Keys",
        "Space",
        "E",
        "Esc",
        "F3",
        "W / S / Enter"
    };

    for (int i = 0; i < 6; ++i)
    {
        float y = 240.0f + i * 53.0f;

        DrawRectangleRec(
            Rectangle{345, y, 590, 44},
            Fade(Theme::SURFACE, 0.8f)
        );

        FontManager::Draw(
            actions[i],
            365, y + 10, 21,
            Theme::TEXT_PRIMARY
        );

        float width =
            FontManager::Measure(keys[i], 20);

        FontManager::Draw(
            keys[i],
            915 - width,
            y + 11, 20,
            Theme::GOLD_LIGHT
        );
    }

    UI::Button(
        BackButton(),
        "Back to Menu",
        true
    );
}

void Game::RenderSettings() const
{
    MenuBackground::Draw(backgroundTime);

    DrawScreenFrame();

    UI::DrawPanel(
        Rectangle{300, 65, 680, 605},
        0.96f
    );

    Heading(
        "SETTINGS",
        100, 52.0f
    );

    CenterText(
        "Customize your experience",
        170, 20,
        Theme::TEXT_SECONDARY
    );

    UI::DrawDecorativeLine(
        CENTER_X, 210, 450
    );

    FontManager::Draw(
        "DISPLAY",
        350, 245, 18,
        Theme::GOLD_LIGHT
    );

    FontManager::Draw(
        "Show FPS Counter",
        350, 302, 23,
        Theme::TEXT_PRIMARY
    );

    UI::Button(
        SettingsButton(0),
        showFPS ? "On" : "Off",
        selectedSettingsItem == 0
    );

    FontManager::Draw(
        "Background Animation",
        350, 387, 23,
        Theme::TEXT_PRIMARY
    );

    UI::Button(
        SettingsButton(1),
        animatedBackground ? "On" : "Off",
        selectedSettingsItem == 1
    );

    FontManager::Draw(
        "Resolution",
        350, 475, 23,
        Theme::TEXT_PRIMARY
    );

    FontManager::Draw(
        "1280 x 720",
        720, 475, 22,
        Theme::GOLD_LIGHT
    );

    CenterText(
        "Audio settings will be added with the sound system.",
        545, 17,
        Theme::TEXT_SECONDARY
    );

    UI::Button(
        BackButton(),
        "Back to Menu",
        selectedSettingsItem == 2
    );
}


void Game::UpdateNewAdventure()
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        state = GameState::PAUSED;
        return;
    }

    if (MouseMoved())
    {
        for (int i = 0; i < 2; ++i)
        {
            if (Hovered(ConfirmButton(i)))
            {
                selectedConfirmItem = i;
            }
        }
    }

    if (IsKeyPressed(KEY_LEFT) ||
        IsKeyPressed(KEY_RIGHT) ||
        IsKeyPressed(KEY_A) ||
        IsKeyPressed(KEY_D) ||
        IsKeyPressed(KEY_TAB))
    {
        selectedConfirmItem =
            1 - selectedConfirmItem;
    }

    for (int i = 0; i < 2; ++i)
    {
        if (Clicked(ConfirmButton(i)))
        {
            ActivateConfirmItem(i);
            return;
        }
    }

    if (IsKeyPressed(KEY_ENTER))
    {
        ActivateConfirmItem(
            selectedConfirmItem
        );
    }
}

void Game::ActivateConfirmItem(int index)
{
    if (index == 0)
    {
        state = GameState::PAUSED;
        return;
    }

    if (index == 1)
    {
        gameplay.Reset();

        LevelSelector::Reset();

        selectedPauseItem = 0;
        selectedConfirmItem = 0;

        state = GameState::PLAYING;
    }
}

void Game::RenderNewAdventure() const
{
    DrawRectangle(
        0, 0,
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        Fade(BLACK, 0.88f)
    );

    UI::DrawPanel(
        Rectangle{330, 105, 620, 510},
        0.98f
    );

    Heading(
        "NEW ADVENTURE",
        145, 42.0f
    );

    CenterText(
        "Are you ready to begin again?",
        205, 23,
        Theme::TEXT_PRIMARY
    );

    UI::DrawDecorativeLine(
        CENTER_X, 250, 470
    );

    CenterText(
        "Your current adventure will end.",
        275, 21,
        Theme::TEXT_SECONDARY
    );

    DrawRectangleRec(
        Rectangle{385, 320, 510, 135},
        Fade(Theme::BACKGROUND, 0.8f)
    );

    CenterText(
        "Return to Level 01",
        335, 20,
        Theme::GOLD_LIGHT
    );

    CenterText(
        "Restore full health and reset gold",
        370, 19,
        Theme::TEXT_PRIMARY
    );

    CenterText(
        "Unlocked chambers will be preserved",
        410, 18,
        Theme::SUCCESS
    );

    UI::Button(
        ConfirmButton(0),
        "Cancel",
        selectedConfirmItem == 0
    );

    UI::Button(
        ConfirmButton(1),
        "Start Adventure",
        selectedConfirmItem == 1
    );

    CenterText(
        "Left / Right to Select | Enter to Confirm",
        565, 16,
        Theme::TEXT_SECONDARY
    );
}
