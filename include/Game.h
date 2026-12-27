#pragma once

#include "GameState.h"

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
    float elapsedTime;
    float backgroundTime;

    int selectedMenuItem;
    int selectedPauseItem;
    int selectedSettingsItem;

    bool showFPS;
    bool animatedBackground;

    void Update(float deltaTime);
    void UpdateMainMenu();
    void UpdatePaused();
    void UpdateSettings();

    void Render() const;

    void RenderMainMenu() const;
    void RenderGameplay() const;
    void RenderPaused() const;
    void RenderControls() const;
    void RenderSettings() const;

    void ActivateMenuItem(int index);
    void ActivatePauseItem(int index);
    void ActivateSettingsItem(int index);
};
