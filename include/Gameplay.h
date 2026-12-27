#pragma once

#include "Player.h"
#include "Dungeon.h"
#include "CombatSystem.h"
#include "ItemSystem.h"
#include "HazardSystem.h"
#include "ProgressManager.h"
#include "AdventureState.h"
#include "raylib.h"

class Gameplay
{
public:
    Gameplay();

    void Reset();
    void RestartLevel();
    void LoadLevel(int level);

    void Update(float deltaTime);
    void Draw() const;

    bool IsPlayerAlive() const;
    bool IsLevelComplete() const;

    int GetCurrentLevel() const;
    int GetTotalCoins() const;
    int GetLevelCoins() const;

private:
    Player player;
    Dungeon dungeon;
    CombatSystem combat;
    ItemSystem items;
    HazardSystem hazards;

    ProgressManager progress;
    AdventureState adventure;

    float elapsedTime;
    bool levelComplete;
    bool saveSuccessful;

    void EnterLevel(
        int level,
        int health,
        int gold
    );

    void InitializeLevel();
    void AdvanceLevel();

    bool IsNearExit() const;

    void DrawDungeon() const;
    void DrawTorch(float x, float y) const;
    void DrawHUD() const;
    void DrawFooter() const;
    void DrawExitPrompt() const;
    void DrawCompletionOverlay() const;
};
