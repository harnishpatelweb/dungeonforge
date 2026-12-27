#pragma once

#include "Player.h"
#include "Dungeon.h"
#include "CombatSystem.h"
#include "raylib.h"

class Gameplay
{
public:
    Gameplay();

    void Reset();
    void LoadLevel(int level);

    void Update(float deltaTime);
    void Draw() const;

    bool IsPlayerAlive() const;

private:
    Player player;
    Dungeon dungeon;
    CombatSystem combat;

    float elapsedTime;

    void DrawDungeon() const;
    void DrawTorch(float x, float y) const;
    void DrawHUD() const;
    void DrawFooter() const;
};
