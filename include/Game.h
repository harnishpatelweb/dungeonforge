#pragma once

#include "GameState.h"
#include "Gameplay.h"

class Game
{
public:
    Game();
    ~Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void Run();

private:
    GameState state;
    Gameplay gameplay;

    float elapsedTime;
    float backgroundTime;

    int selectedMenuItem;
    int selectedPauseItem;
    int selectedSettingsItem;

    bool showFPS;
    bool animatedBackground;

    int selectedConfirmItem = 0;

    void Update(float deltaTime);
    void UpdateMainMenu();
    void UpdatePaused();
    void UpdateSettings();
    void UpdateNewAdventure();

    void Render() const;

    void RenderMainMenu() const;
    void RenderGameplay() const;
    void RenderPaused() const;
    void RenderControls() const;
    void RenderSettings() const;
    void RenderNewAdventure() const;

    void ActivateMenuItem(int index);
    void ActivatePauseItem(int index);
    void ActivateSettingsItem(int index);
    void ActivateConfirmItem(int index);
};
