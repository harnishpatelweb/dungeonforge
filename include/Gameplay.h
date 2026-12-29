#pragma once

#include "Player.h"
#include "Dungeon.h"
#include "CombatSystem.h"
#include "ItemSystem.h"
#include "HazardSystem.h"
#include "ProgressManager.h"
#include "AdventureState.h"
#include "Merchant.h"
#include <string>
#include "raylib.h"

class Gameplay
{
public:
    Gameplay();

    void Reset();
    bool StartNewAdventure();
    void RestartLevel();
    void LoadLevel(int level);

    void Update(float deltaTime);
    void Draw() const;

    bool IsPlayerAlive() const;
    bool IsLevelComplete() const;
    bool IsVictory() const;
    bool VictoryMenuRequested() const;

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
    bool victoryMenuRequested = false;
    int goldSpent = 0;

    bool merchantOpen = false;
    bool purchaseSuccessful = false;

    std::string merchantMessage =
        "Choose your equipment wisely.";

    void UpdateMerchant();
    int MerchantAccessLevel() const;

    PurchaseResult PurchaseEquipment(ShopItem item);

    void EnterLevel(
        int level,
        int health,
        int gold,
        const Equipment& equipment = Equipment{}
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
