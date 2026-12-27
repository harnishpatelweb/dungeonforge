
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

    void Update(float deltaTime);
    void Render() const;

    void RenderMainMenu() const;
    void RenderGameplay() const;
    void RenderPaused() const;
};
