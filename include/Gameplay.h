#pragma once

#include "Player.h"
#include "raylib.h"

class Gameplay
{
public:
    Gameplay();

    void Reset();
    void Update(float deltaTime);
    void Draw() const;

    bool IsPlayerAlive() const;

private:
    Player player;

    Rectangle arena;
    float elapsedTime;

    void DrawDungeon() const;
    void DrawTorch(float x, float y) const;
    void DrawHUD() const;
    void DrawFooter() const;
};
