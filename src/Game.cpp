#include "LevelSelector.h"
#include "InputManager.h"
#include "Game.h"
#include "DisplayManager.h"
#include "AudioManager.h"
#include "VisualEffects.h"
#include "Preferences.h"
#include <algorithm>
#include <cmath>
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
    constexpr int PAUSE_COUNT = 6;
    constexpr int SETTINGS_COUNT = 10;

    GameState settingsReturnState =
        GameState::MAIN_MENU;

    const char* MENU_LABELS[MENU_COUNT] = {
        "Play Game",
        "Controls",
        "Settings",
        "Exit Game"
    };

    const char* PAUSE_LABELS[PAUSE_COUNT] = {
        "Resume Game",
        "Settings",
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
            225.0f + index * 61.0f,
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
        if (index < 3)
        {
            return Rectangle{
                635, 160.0f + index * 50.0f,
                260, 30
            };
        }

        if (index < 8)
        {
            return Rectangle{
                745, 325.0f + (index - 3) * 48.0f,
                150, 38
            };
        }

        return Rectangle{
            385.0f + (index - 8) * 265.0f,
            595, 245, 48
        };
    }

    float SettingsVolume(int index)
    {
        if (index == 0)
            return AudioManager::GetMasterVolume();

        if (index == 1)
            return AudioManager::GetMusicVolume();

        return AudioManager::GetEffectsVolume();
    }

    void ChangeSettingsVolume(int index, float value)
    {
        value = std::clamp(value, 0.0f, 1.0f);

        if (index == 0)
            AudioManager::SetMasterVolume(value);
        else if (index == 1)
            AudioManager::SetMusicVolume(value);
        else
            AudioManager::SetEffectsVolume(value);
    }

    int activeVolumeSlider = -1;
    bool settingsSaveFailed = false;

    bool SavePreferences(
        bool showFPS,
        bool animatedBackground)
    {
        Preferences preferences;

        preferences.masterVolume =
            AudioManager::GetMasterVolume();

        preferences.musicVolume =
            AudioManager::GetMusicVolume();

        preferences.effectsVolume =
            AudioManager::GetEffectsVolume();

        preferences.screenShake =
            VisualEffects::IsShakeEnabled();

        preferences.showFPS = showFPS;

        preferences.animatedBackground =
            animatedBackground;

        preferences.fullscreen =
            IsWindowFullscreen();

        preferences.mobileControls =
            InputManager::TouchControlsEnabled();

        return preferences.Save(
            Preferences::DefaultPath()
        );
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
    SetConfigFlags(
        FLAG_MSAA_4X_HINT |
        FLAG_WINDOW_RESIZABLE
    );

    InitWindow(
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        Config::WINDOW_TITLE
    );

    SetWindowMinSize(640, 360);

    DisplayManager::Initialize();

    SetTargetFPS(Config::TARGET_FPS);
    SetExitKey(KEY_NULL);

    FontManager::Load();

    AudioManager::Initialize();

    Preferences preferences;

    preferences.Load(
        Preferences::DefaultPath()
    );

    AudioManager::SetMasterVolume(
        preferences.masterVolume
    );

    AudioManager::SetMusicVolume(
        preferences.musicVolume
    );

    AudioManager::SetEffectsVolume(
        preferences.effectsVolume
    );

    VisualEffects::SetShakeEnabled(
        preferences.screenShake
    );

    showFPS = preferences.showFPS;
    animatedBackground =
        preferences.animatedBackground;

    InputManager::SetTouchControls(
        preferences.mobileControls
    );

    if (preferences.fullscreen &&
        !IsWindowFullscreen())
    {
        DisplayManager::RequestFullscreenToggle();
    }
    AudioManager::SetMusic(MusicTrack::MENU);
}

Game::~Game()
{
    SavePreferences(
        showFPS, animatedBackground
    );

    AudioManager::Shutdown();

    FontManager::Unload();
    DisplayManager::Shutdown();

    CloseWindow();
}

void Game::Run()
{
    while (!WindowShouldClose() &&
           state != GameState::EXIT)
    {
        float deltaTime = std::clamp(
            GetFrameTime(), 0.0f, 0.05f
        );

        GameState previousState = state;

        bool wasVictory =
            state == GameState::PLAYING &&
            gameplay.IsVictory();

        DisplayManager::Update();

        if (DisplayManager::IsTransitioning())
        {
            AudioManager::Update(deltaTime);
            Render();
            continue;
        }

        InputManager::Update();

        Update(deltaTime);

        bool victory =
            state == GameState::PLAYING &&
            gameplay.IsVictory();

        if (state == GameState::GAME_OVER)
        {
            AudioManager::SetMusic(MusicTrack::NONE);

            if (previousState != GameState::GAME_OVER)
            {
                AudioManager::Play(
                    SoundEffect::DEFEAT
                );
            }
        }
        else if (victory)
        {
            AudioManager::SetMusic(MusicTrack::NONE);

            if (!wasVictory)
            {
                AudioManager::Play(
                    SoundEffect::VICTORY
                );
            }
        }
        else if (
            state == GameState::PLAYING ||
            state == GameState::PAUSED ||
            (state == GameState::SETTINGS &&
             settingsReturnState == GameState::PAUSED) ||
            state == GameState::CONFIRM_NEW_ADVENTURE
        )
        {
            AudioManager::SetMusic(
                gameplay.GetCurrentLevel() ==
                    Config::TOTAL_LEVELS
                ? MusicTrack::BOSS
                : MusicTrack::DUNGEON
            );
        }
        else if (state != GameState::EXIT)
        {
            AudioManager::SetMusic(MusicTrack::MENU);
        }

        AudioManager::Update(deltaTime);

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
    AudioManager::Play(SoundEffect::MENU);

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
            settingsReturnState =
                GameState::MAIN_MENU;

            selectedSettingsItem = 0;
            activeVolumeSlider = -1;
            settingsSaveFailed = false;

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
    AudioManager::Play(SoundEffect::MENU);

    switch (index)
    {
        case 0:
            state = GameState::PLAYING;
            break;

        case 1:
            settingsReturnState =
                GameState::PAUSED;

            selectedSettingsItem = 0;
            activeVolumeSlider = -1;
            settingsSaveFailed = false;

            state = GameState::SETTINGS;
            break;

        case 2:
            gameplay.RestartLevel();
            state = GameState::PLAYING;
            break;

        case 3:
            selectedConfirmItem = 0;
            state = GameState::CONFIRM_NEW_ADVENTURE;
            break;

        case 4:
            state = GameState::MAIN_MENU;
            selectedMenuItem = 0;
            break;

        case 5:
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
        ActivateSettingsItem(9);
        return;
    }

    if (IsKeyPressed(KEY_DOWN) ||
        IsKeyPressed(KEY_S))
    {
        selectedSettingsItem =
            (selectedSettingsItem + 1) %
            SETTINGS_COUNT;
    }

    if (IsKeyPressed(KEY_UP) ||
        IsKeyPressed(KEY_W))
    {
        selectedSettingsItem =
            (selectedSettingsItem +
             SETTINGS_COUNT - 1) %
            SETTINGS_COUNT;
    }

    if (selectedSettingsItem < 3)
    {
        float value =
            SettingsVolume(selectedSettingsItem);

        if (IsKeyPressed(KEY_LEFT) ||
            IsKeyPressed(KEY_A))
        {
            ChangeSettingsVolume(
                selectedSettingsItem,
                value - 0.05f
            );
        }

        if (IsKeyPressed(KEY_RIGHT) ||
            IsKeyPressed(KEY_D))
        {
            ChangeSettingsVolume(
                selectedSettingsItem,
                value + 0.05f
            );
        }
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        for (int i = 0; i < 3; ++i)
        {
            if (Hovered(SettingsButton(i)))
            {
                activeVolumeSlider = i;
                selectedSettingsItem = i;
                break;
            }
        }
    }

    if (activeVolumeSlider >= 0)
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            Rectangle bounds =
                SettingsButton(activeVolumeSlider);

            float value =
                (GetMousePosition().x - bounds.x) /
                bounds.width;

            value = std::round(
                std::clamp(value, 0.0f, 1.0f) *
                20.0f
            ) / 20.0f;

            ChangeSettingsVolume(
                activeVolumeSlider, value
            );

            return;
        }

        activeVolumeSlider = -1;
    }

    for (int i = 3; i < SETTINGS_COUNT; ++i)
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
        ActivateSettingsItem(
            selectedSettingsItem
        );
    }
}

void Game::ActivateSettingsItem(int index)
{
    switch (index)
    {
        case 0:
        case 1:
        case 2:
            AudioManager::Play(
                SoundEffect::MENU
            );
            break;

        case 3:
            VisualEffects::SetShakeEnabled(
                !VisualEffects::IsShakeEnabled()
            );
            break;

        case 4:
            showFPS = !showFPS;
            break;

        case 5:
            animatedBackground =
                !animatedBackground;
            break;

        case 6:
            DisplayManager::RequestFullscreenToggle();
            break;

        case 7:
            InputManager::SetTouchControls(
                !InputManager::TouchControlsEnabled()
            );
            break;

        case 8:
        {
            Preferences defaults;

            AudioManager::SetMasterVolume(
                defaults.masterVolume
            );

            AudioManager::SetMusicVolume(
                defaults.musicVolume
            );

            AudioManager::SetEffectsVolume(
                defaults.effectsVolume
            );

            VisualEffects::SetShakeEnabled(
                defaults.screenShake
            );

            if (IsWindowFullscreen())
                DisplayManager::RequestFullscreenToggle();

            InputManager::SetTouchControls(
                defaults.mobileControls
            );

            showFPS = defaults.showFPS;

            animatedBackground =
                defaults.animatedBackground;

            break;
        }

        case 9:
            settingsSaveFailed =
                !SavePreferences(
                    showFPS,
                    animatedBackground
                );

            if (!settingsSaveFailed)
            {
                state = settingsReturnState;
                activeVolumeSlider = -1;
            }

            break;

        default:
            break;
    }
}

void Game::Render() const
{
    DisplayManager::BeginFrame();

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
        DrawRectangle(
            Config::SCREEN_WIDTH - 115,
            Config::SCREEN_HEIGHT - 15,
            110, 15,
            Fade(BLACK, 0.65f)
        );

        DrawText(
            TextFormat("%d FPS", GetFPS()),
            Config::SCREEN_WIDTH - 85,
            Config::SCREEN_HEIGHT - 14,
            12,
            Theme::GOLD_LIGHT
        );
    }

    DisplayManager::EndFrame();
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
        "WASD / Arrows / Joystick",
        "Space / Attack Button",
        "E / Interact Button",
        "Esc / Pause Button",
        "F3 | F2: Touch Mode",
        "W / S / Enter / Tap"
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
    DrawRectangleGradientV(
        0, 0,
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        Color{24, 28, 38, 255},
        Theme::BACKGROUND
    );

    UI::DrawPanel(
        Rectangle{290, 25, 700, 670},
        0.98f
    );

    UI::DrawHeading(
        "SETTINGS",
        CENTER_X, 50, 44,
        Theme::ACCENT_GOLD
    );

    FontManager::DrawCentered(
        "Personalize your adventure",
        CENTER_X, 108, 20,
        Theme::TEXT_SECONDARY
    );

    UI::DrawDecorativeLine(
        CENTER_X, 140, 570
    );

    const char* volumeLabels[] = {
        "Master Volume",
        "Music Volume",
        "Sound Effects"
    };

    for (int i = 0; i < 3; ++i)
    {
        Rectangle bounds = SettingsButton(i);

        float value = SettingsVolume(i);

        Color color =
            selectedSettingsItem == i
            ? Theme::GOLD_LIGHT
            : Theme::TEXT_PRIMARY;

        FontManager::Draw(
            volumeLabels[i],
            355, bounds.y + 3,
            22, color
        );

        Rectangle track{
            bounds.x,
            bounds.y + 10,
            bounds.width,
            10
        };

        DrawRectangleRounded(
            track, 0.8f, 6,
            Color{55, 61, 73, 255}
        );

        if (value > 0)
        {
            DrawRectangleRounded(
                Rectangle{
                    track.x, track.y,
                    track.width * value,
                    track.height
                },
                0.8f, 6,
                Theme::ACCENT_GOLD
            );
        }

        Vector2 knob{
            track.x + track.width * value,
            track.y + 5
        };

        DrawCircleV(
            knob, 10,
            Theme::GOLD_DARK
        );

        DrawCircleV(
            knob, 7,
            Theme::GOLD_LIGHT
        );

        FontManager::DrawCentered(
            TextFormat(
                "%d%%",
                static_cast<int>(
                    std::round(value * 100)
                )
            ),
            935, bounds.y + 4,
            18, Theme::GOLD_LIGHT
        );
    }

    UI::DrawDecorativeLine(
        CENTER_X, 310, 570
    );

    const char* toggleLabels[] = {
        "Screen Shake",
        "Show FPS",
        "Animated Background",
        "Fullscreen",
        "Mobile Controls"
    };

    bool values[] = {
        VisualEffects::IsShakeEnabled(),
        showFPS,
        animatedBackground,
        IsWindowFullscreen(),
        InputManager::TouchControlsEnabled()
    };

    for (int i = 0; i < 5; ++i)
    {
        Rectangle button =
            SettingsButton(i + 3);

        FontManager::Draw(
            toggleLabels[i],
            355, button.y + 9,
            22,
            selectedSettingsItem == i + 3
                ? Theme::GOLD_LIGHT
                : Theme::TEXT_PRIMARY
        );

        UI::Button(
            button,
            values[i] ? "ON" : "OFF",
            selectedSettingsItem == i + 3 ||
                Hovered(button)
        );
    }

    UI::DrawDecorativeLine(
        CENTER_X, 570, 570
    );

    UI::Button(
        SettingsButton(8),
        "Restore Defaults",
        selectedSettingsItem == 8 ||
            Hovered(SettingsButton(8))
    );

    UI::Button(
        SettingsButton(9),
        settingsReturnState == GameState::PAUSED
            ? "Back to Pause"
            : "Save & Back",
        selectedSettingsItem == 9 ||
            Hovered(SettingsButton(9))
    );

    FontManager::DrawCentered(
        settingsSaveFailed
            ? "Unable to save settings - Please retry"
            : "Mouse or arrows to adjust | Esc to save",
        CENTER_X, 663, 16,
        settingsSaveFailed
            ? Theme::DANGER
            : Theme::TEXT_SECONDARY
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

namespace
{
    bool newAdventureSaveFailed = false;
}

void Game::ActivateConfirmItem(int index)
{
    AudioManager::Play(SoundEffect::MENU);

    if (index == 0)
    {
        state = GameState::PAUSED;
        return;
    }

    if (index == 1)
    {
        newAdventureSaveFailed =
            !gameplay.StartNewAdventure();

        if (newAdventureSaveFailed)
            return;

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
        newAdventureSaveFailed
            ? "Unable to save progress. Please retry."
            : "Your personal settings will be preserved.",
        275, 21,
        newAdventureSaveFailed
            ? Theme::DANGER
            : Theme::TEXT_SECONDARY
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
        "Reset gold, equipment and restore health",
        370, 19,
        Theme::TEXT_PRIMARY
    );

    CenterText(
        "All chamber progress will be reset",
        410, 18,
        Theme::DANGER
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
