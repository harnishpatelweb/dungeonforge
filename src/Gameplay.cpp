#include "LevelData.h"
#include "Gameplay.h"
#include "MerchantUI.h"
#include "Config.h"
#include "Theme.h"
#include "FontManager.h"
#include "LevelSelector.h"
#include "InputManager.h"
#include "UI.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace
{
    constexpr int TILE = 40;

    float Noise(int x, int y)
    {
        std::uint32_t n =
            static_cast<std::uint32_t>(x) * 374761393u +
            static_cast<std::uint32_t>(y) * 668265263u;

        n = (n ^ (n >> 13)) * 1274126177u;

        return static_cast<float>(n & 1023u) / 1023.0f;
    }

    Color LevelLight(int level)
    {
        return LevelData::Get(level).torch;
    }

    Color LevelStone(int level, int shade)
    {
        Color base = LevelData::Get(level).stone;

        auto channel = [shade](int value)
        {
            return static_cast<unsigned char>(
                std::clamp(value + shade - 65, 0, 255)
            );
        };

        return Color{
            channel(base.r),
            channel(base.g),
            channel(base.b),
            255
        };
    }

    Rectangle ContinueButton()
    {
        return Rectangle{475, 490, 330, 52};
    }
}

Gameplay::Gameplay()
    : elapsedTime(0.0f),
      levelComplete(false),
      saveSuccessful(true)
{
    Reset();
}

void Gameplay::Reset()
{
    adventure.Reset();

    EnterLevel(
        1,
        Config::PLAYER_MAX_HEALTH,
        0
    );
}

void Gameplay::LoadLevel(int level)
{
    if (!progress.IsUnlocked(level))
        return;

    // Selecting a chamber starts a fresh run.
    EnterLevel(
        level,
        Config::PLAYER_MAX_HEALTH,
        0
    );
}

void Gameplay::EnterLevel(
    int level,
    int health,
    int gold,
    const Equipment& equipment)
{
    if (!progress.IsUnlocked(level))
        return;

    adventure.EnterLevel(
        level,
        health,
        gold,
        equipment
    );

    InitializeLevel();
}

void Gameplay::InitializeLevel()
{
    dungeon.LoadLevel(adventure.GetLevel());

    elapsedTime = 0.0f;
    levelComplete = false;
    saveSuccessful = true;

    goldSpent = 0;
    merchantOpen = false;
    purchaseSuccessful = false;
    merchantMessage =
        "Choose your equipment wisely.";

    player.ApplyEquipment(
        adventure.GetStartingEquipment()
    );

    player.Reset(
        dungeon.GetSpawnPosition()
    );

    player.SetHealth(
        adventure.GetStartingHealth()
    );

    combat.Reset(dungeon);
    items.Reset(dungeon);
    hazards.Reset(dungeon);

    LevelSelector::Reset();
}

void Gameplay::RestartLevel()
{
    InitializeLevel();
}

void Gameplay::AdvanceLevel()
{
    if (!levelComplete)
        return;

    int nextLevel = dungeon.GetLevel() + 1;

    if (nextLevel > Config::TOTAL_LEVELS)
    {
        Reset();
        return;
    }

    if (!progress.IsUnlocked(nextLevel))
        return;

    int health = player.GetHealth();
    int gold = GetTotalCoins();

    Equipment equipment =
        player.GetEquipment();

    EnterLevel(
        nextLevel,
        health,
        gold,
        equipment
    );
}

int Gameplay::GetCurrentLevel() const
{
    return dungeon.GetLevel();
}

int Gameplay::GetTotalCoins() const
{
    return std::max(
        0,
        adventure.CalculateTotalGold(
            combat.GetCoins(),
            items.GetCoins()
        ) - goldSpent
    );
}

int Gameplay::GetLevelCoins() const
{
    return combat.GetCoins() +
           items.GetCoins();
}

bool Gameplay::IsPlayerAlive() const
{
    return player.IsAlive();
}

bool Gameplay::IsLevelComplete() const
{
    return levelComplete;
}

bool Gameplay::IsNearExit() const
{
    Rectangle exit = dungeon.GetExitBounds();

    Rectangle entryZone{
        exit.x + 10,
        exit.y,
        exit.width - 20,
        exit.height + 20
    };

    return CheckCollisionPointRec(
        player.GetPosition(),
        entryZone
    );
}

void Gameplay::Update(float deltaTime)
{
    deltaTime = std::clamp(
        deltaTime, 0.0f, 0.05f
    );

    if (merchantOpen)
    {
        UpdateMerchant();
        return;
    }

    if (levelComplete)
    {
        bool clicked =
            CheckCollisionPointRec(
                GetMousePosition(),
                ContinueButton()
            ) &&
            IsMouseButtonPressed(
                MOUSE_BUTTON_LEFT
            );

        if (clicked || IsKeyPressed(KEY_ENTER))
        {
            if (!saveSuccessful)
            {
                saveSuccessful = progress.Save();

                if (!saveSuccessful)
                    return;
            }

            if (dungeon.GetLevel() <
                Config::TOTAL_LEVELS)
            {
                merchantOpen = true;

                merchantMessage =
                    "Choose your equipment wisely.";

                purchaseSuccessful = false;
            }
            else
            {
                AdvanceLevel();
            }
        }

        return;
    }

    bool selectorWasOpen =
        LevelSelector::IsOpen();

    int selectedLevel = LevelSelector::Update(
        dungeon.GetLevel(),
        progress.GetHighestUnlocked(),
        progress.GetHighestCompleted()
    );

    if (selectedLevel != dungeon.GetLevel() &&
        progress.IsUnlocked(selectedLevel))
    {
        LoadLevel(selectedLevel);
        return;
    }

    // Freeze gameplay while selecting chambers.
    if (selectorWasOpen ||
        LevelSelector::IsOpen())
    {
        return;
    }

    elapsedTime += deltaTime;

    player.SetOnIce(
        hazards.IsOnIce(player.GetPosition())
    );

    player.Update(deltaTime, dungeon);

    hazards.Update(deltaTime, player);

    if (!player.IsAlive())
        return;

    combat.Update(
        deltaTime,
        player,
        dungeon
    );

    if (!player.IsAlive())
        return;

    bool enemiesDefeated =
        combat.GetRemainingEnemies() == 0;

    items.Update(
        deltaTime,
        player,
        dungeon,
        enemiesDefeated
    );

    dungeon.SetExitUnlocked(
        enemiesDefeated && items.HasKey()
    );

    // Enter the unlocked doorway automatically.
    if (dungeon.IsExitUnlocked() &&
        IsNearExit())
    {
        levelComplete = true;

        saveSuccessful =
            progress.CompleteLevel(
                dungeon.GetLevel()
            );
    }
}

void Gameplay::DrawDungeon() const
{
    Rectangle arena = dungeon.GetArena();
    int level = dungeon.GetLevel();

    DrawRectangleGradientV(
        0, 0,
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        Theme::SURFACE,
        Theme::BACKGROUND
    );

    Rectangle outerWall{
        arena.x - 20,
        arena.y - 20,
        arena.width + 40,
        arena.height + 40
    };

    DrawRectangleRec(
        outerWall,
        Color{15, 16, 21, 255}
    );

    DrawRectangleRec(arena, Theme::FLOOR);

    int columns =
        static_cast<int>(arena.width) / TILE;

    int rows = static_cast<int>(
        std::ceil(arena.height / TILE)
    );

    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < columns; ++col)
        {
            float x = arena.x + col * TILE;
            float y = arena.y + row * TILE;

            float tileHeight = std::min(
                static_cast<float>(TILE),
                arena.y + arena.height - y
            );

            int shade = 35 +
                static_cast<int>(
                    Noise(col, row) * 13
                );

            DrawRectangleRec(
                Rectangle{
                    x + 1,
                    y + 1,
                    TILE - 2.0f,
                    tileHeight - 2.0f
                },
                LevelStone(level, shade)
            );

            DrawLineEx(
                Vector2{x + 3, y + 3},
                Vector2{x + TILE - 3, y + 3},
                1.0f,
                Fade(WHITE, 0.065f)
            );

            for (int i = 0; i < 4; ++i)
            {
                float px = x + 4 +
                    Noise(col + i, row + 12) *
                    (TILE - 8);

                float py = y + 4 +
                    Noise(row + i, col + 7) *
                    (tileHeight - 8);

                DrawCircleV(
                    Vector2{px, py},
                    0.8f,
                    Fade(BLACK, 0.2f)
                );
            }

            if (Noise(col + 20, row + 30) > 0.86f)
            {
                DrawLineEx(
                    Vector2{x + 8, y + 4},
                    Vector2{x + 15, y + 12},
                    1.0f,
                    Fade(BLACK, 0.3f)
                );
            }
        }
    }

    Color wallColor = LevelStone(level, 65);

    for (int col = 0; col < columns; ++col)
    {
        float x = arena.x + col * TILE;

        Rectangle top{
            x, arena.y - 20,
            TILE - 2.0f, 20
        };

        Rectangle bottom{
            x, arena.y + arena.height,
            TILE - 2.0f, 20
        };

        DrawRectangleRec(top, wallColor);
        DrawRectangleRec(bottom, wallColor);

        DrawRectangleLinesEx(
            top, 1, Theme::BACKGROUND
        );

        DrawRectangleLinesEx(
            bottom, 1, Theme::BACKGROUND
        );
    }

    DrawRectangleRec(
        Rectangle{
            arena.x - 20,
            arena.y,
            20,
            arena.height
        },
        wallColor
    );

    DrawRectangleRec(
        Rectangle{
            arena.x + arena.width,
            arena.y,
            20,
            arena.height
        },
        wallColor
    );

    DrawRectangleLinesEx(
        outerWall, 2.0f,
        Theme::GOLD_DARK
    );

    DrawRectangleGradientV(
        60, 130, 1160, 85,
        Fade(BLACK, 0.5f), BLANK
    );

    DrawRectangleGradientV(
        60, 545, 1160, 85,
        BLANK, Fade(BLACK, 0.45f)
    );

    DrawRectangleGradientH(
        60, 130, 100, 500,
        Fade(BLACK, 0.45f), BLANK
    );

    DrawRectangleGradientH(
        1120, 130, 100, 500,
        BLANK, Fade(BLACK, 0.45f)
    );

    hazards.Draw();

    dungeon.Draw(elapsedTime);

    DrawTorch(100, 155);
    DrawTorch(1180, 155);
    DrawTorch(100, 600);
    DrawTorch(1180, 600);
}

void Gameplay::DrawTorch(float x, float y) const
{
    Color light = LevelLight(
        dungeon.GetLevel()
    );

    float flicker =
        0.90f +
        std::sin(elapsedTime * 9.0f + x) * 0.08f;

    DrawCircleGradient(
        Vector2{x, y},
        175.0f * flicker,
        Fade(light, 0.25f),
        BLANK
    );

    DrawCircleGradient(
        Vector2{x, y},
        65.0f * flicker,
        Fade(light, 0.30f),
        BLANK
    );

    DrawRectangleRec(
        Rectangle{x - 5, y, 10, 22},
        Color{65, 43, 28, 255}
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y),
        11, 5,
        Color{95, 65, 35, 255}
    );

    float sway =
        std::sin(elapsedTime * 6.0f + x) * 3;

    DrawEllipse(
        static_cast<int>(x + sway),
        static_cast<int>(y - 12),
        8, 16 * flicker,
        light
    );

    DrawEllipse(
        static_cast<int>(x),
        static_cast<int>(y - 7),
        4, 10 * flicker,
        Color{255, 235, 180, 255}
    );
}

void Gameplay::DrawHUD() const
{
    DrawRectangle(
        0, 0,
        Config::SCREEN_WIDTH, 90,
        Theme::PANEL
    );

    DrawRectangle(
        0, 88,
        Config::SCREEN_WIDTH, 2,
        Theme::GOLD_DARK
    );

    DrawTextEx(
        FontManager::Title(),
        "DUNGEONFORGE",
        Vector2{30, 10},
        24, 1.0f,
        Theme::ACCENT_GOLD
    );

    Rectangle healthBar{30, 45, 260, 25};

    float healthRatio =
        static_cast<float>(player.GetHealth()) /
        player.GetMaxHealth();

    healthRatio = std::clamp(
        healthRatio, 0.0f, 1.0f
    );

    DrawRectangleRec(
        healthBar,
        Color{65, 25, 31, 255}
    );

    if (healthRatio > 0.0f)
    {
        DrawRectangleGradientV(
            33, 48,
            static_cast<int>(254 * healthRatio),
            19,
            Color{218, 74, 80, 255},
            Color{130, 31, 40, 255}
        );
    }

    DrawRectangleLinesEx(
        healthBar, 2,
        Theme::GOLD_DARK
    );

    FontManager::DrawCentered(
        TextFormat(
            "%d / %d HP",
            player.GetHealth(),
            player.GetMaxHealth()
        ),
        160, 47, 18,
        Theme::TEXT_PRIMARY
    );

    FontManager::DrawCentered(
        dungeon.GetName(),
        640, 12, 30,
        Theme::ACCENT_GOLD,
        true
    );

    FontManager::DrawCentered(
        TextFormat(
            "LEVEL %02d / %02d",
            dungeon.GetLevel(),
            Config::TOTAL_LEVELS
        ),
        640, 52, 18,
        Theme::TEXT_SECONDARY
    );

    int remaining = combat.GetRemainingEnemies();
    int total = combat.GetTotalEnemies();

    FontManager::Draw(
        TextFormat(
            "Enemies: %d / %d",
            remaining,
            total
        ),
        910, 12, 18,
        remaining == 0
            ? Theme::SUCCESS
            : Theme::TEXT_PRIMARY
    );

    FontManager::Draw(
        items.HasKey()
            ? "Key: Acquired"
            : "Key: Missing",
        910, 36, 16,
        items.HasKey()
            ? Theme::GOLD_LIGHT
            : Theme::TEXT_SECONDARY
    );

    FontManager::Draw(
        dungeon.IsExitUnlocked()
            ? "EXIT OPEN"
            : "EXIT LOCKED",
        910, 60, 14,
        dungeon.IsExitUnlocked()
            ? Theme::SUCCESS
            : Theme::GOLD_LIGHT
    );

    DrawCircleV(
        Vector2{1110, 29},
        12, Theme::GOLD_DARK
    );

    DrawCircleV(
        Vector2{1110, 29},
        9, Theme::ACCENT_GOLD
    );

    FontManager::Draw(
        TextFormat("%03d", GetTotalCoins()),
        1132, 16, 25,
        Theme::GOLD_LIGHT
    );

    FontManager::Draw(
        "Gold",
        1132, 48, 16,
        Theme::TEXT_SECONDARY
    );

    const char* objective;

    if (remaining > 0)
    {
        objective =
            "Defeat all enemies to reveal the dungeon key";
    }
    else if (!items.HasKey())
    {
        objective =
            "Find and collect the golden dungeon key";
    }
    else
    {
        objective =
            "Exit unlocked - Walk through the open doorway";
    }

    FontManager::DrawCentered(
        objective,
        640, 93, 15,
        dungeon.IsExitUnlocked()
            ? Theme::SUCCESS
            : Theme::GOLD_LIGHT
    );
}

void Gameplay::DrawExitPrompt() const
{
    if (!player.IsAlive() ||
        !dungeon.IsExitUnlocked())
    {
        return;
    }

    Rectangle exit = dungeon.GetExitBounds();

    float centerX =
        exit.x + exit.width / 2.0f;

    float pulse =
        0.75f +
        std::sin(elapsedTime * 4.0f) * 0.25f;

    float y = exit.y + 72 +
        std::sin(elapsedTime * 3.0f) * 4;

    DrawTriangle(
        Vector2{centerX, y - 12},
        Vector2{centerX - 9, y + 3},
        Vector2{centerX + 9, y + 3},
        Fade(Theme::GOLD_LIGHT, pulse)
    );
}

void Gameplay::DrawFooter() const
{
    FontManager::Draw(
        "WASD - Move",
        40, 675, 17,
        Theme::TEXT_SECONDARY
    );

    FontManager::Draw(
        "Space - Attack",
        190, 675, 17,
        Theme::TEXT_SECONDARY
    );

    FontManager::Draw(
        "E - Interact",
        365, 675, 17,
        Theme::TEXT_SECONDARY
    );

    FontManager::Draw(
        "Esc - Pause",
        495, 675, 17,
        Theme::TEXT_SECONDARY
    );

    LevelSelector::Draw(
        dungeon.GetLevel(),
        progress.GetHighestUnlocked(),
        progress.GetHighestCompleted()
    );
}

void Gameplay::DrawCompletionOverlay() const
{
    DrawRectangle(
        0, 0,
        Config::SCREEN_WIDTH,
        Config::SCREEN_HEIGHT,
        Fade(BLACK, 0.85f)
    );

    UI::DrawPanel(
        Rectangle{340, 105, 600, 490},
        0.98f
    );

    UI::DrawHeading(
        "LEVEL COMPLETE",
        640, 145, 44,
        Theme::ACCENT_GOLD
    );

    FontManager::DrawCentered(
        dungeon.GetName(),
        640, 210, 23,
        Theme::TEXT_PRIMARY
    );

    UI::DrawDecorativeLine(
        640, 255, 440
    );

    FontManager::DrawCentered(
        TextFormat(
            "Enemies defeated: %d / %d",
            combat.GetTotalEnemies(),
            combat.GetTotalEnemies()
        ),
        640, 280, 23,
        Theme::TEXT_PRIMARY
    );

    FontManager::DrawCentered(
        TextFormat(
            "Gold earned: %d",
            GetLevelCoins()
        ),
        640, 320, 23,
        Theme::GOLD_LIGHT
    );

    FontManager::DrawCentered(
        TextFormat(
            "Health remaining: %d / %d",
            player.GetHealth(),
            player.GetMaxHealth()
        ),
        640, 360, 23,
        Theme::SUCCESS
    );

    FontManager::DrawCentered(
        TextFormat(
            "Treasure chests opened: %d",
            items.GetChestsOpened()
        ),
        640, 400, 21,
        Theme::TEXT_SECONDARY
    );

    FontManager::DrawCentered(
        TextFormat(
            "Potions collected: %d",
            items.GetPotionsCollected()
        ),
        640, 435, 21,
        Theme::TEXT_SECONDARY
    );

    UI::Button(
        ContinueButton(),
        dungeon.GetLevel() < Config::TOTAL_LEVELS
            ? "Visit Merchant"
            : "Play Again",
        true
    );

    FontManager::DrawCentered(
        saveSuccessful
            ? "Progress saved | Click or press Enter"
            : "Save failed - Click or press Enter to retry",
        640, 560, 16,
        saveSuccessful
            ? Theme::TEXT_SECONDARY
            : Theme::DANGER
    );
}

void Gameplay::Draw() const
{
    if (merchantOpen)
    {
        MerchantUI::Draw(
            dungeon.GetLevel(),
            GetTotalCoins(),
            player.GetHealth(),
            player.GetEquipment(),
            merchantMessage.c_str(),
            purchaseSuccessful
        );

        return;
    }

    DrawDungeon();

    items.Draw();

    player.Draw();
    combat.Draw();

    items.DrawInteractionPrompt(
        player,
        dungeon
    );

    DrawExitPrompt();

    hazards.DrawDarkness(
        player.GetPosition()
    );

    const char* warning =
        hazards.GetWarning();

    if (warning[0] != '\0')
    {
        DrawRectangleRec(
            Rectangle{390, 540, 500, 34},
            Fade(Theme::BACKGROUND, 0.94f)
        );

        FontManager::DrawCentered(
            warning,
            640, 547, 19,
            Theme::DANGER
        );
    }

    DrawHUD();
    DrawFooter();

    if (levelComplete)
    {
        DrawCompletionOverlay();
    }
}


PurchaseResult Gameplay::PurchaseEquipment(
    ShopItem item)
{
    if (!levelComplete || !saveSuccessful)
        return PurchaseResult::INVALID_ITEM;

    if (dungeon.GetLevel() >= Config::TOTAL_LEVELS)
        return PurchaseResult::INVALID_ITEM;

    int gold = GetTotalCoins();
    int previousGold = gold;

    int health = player.GetHealth();

    Equipment equipment =
        player.GetEquipment();

    PurchaseResult result = Merchant::Purchase(
        item,
        dungeon.GetLevel(),
        gold,
        health,
        equipment
    );

    if (result != PurchaseResult::SUCCESS)
        return result;

    goldSpent += previousGold - gold;

    player.ApplyEquipment(equipment);
    player.SetHealth(health);

    return PurchaseResult::SUCCESS;
}


void Gameplay::UpdateMerchant()
{
    int index = MerchantUI::GetClickedProduct();

    const auto& catalog = Merchant::Catalog();

    if (index >= 0 &&
        index < static_cast<int>(catalog.size()))
    {
        const ShopProduct& product = catalog[index];

        PurchaseResult result =
            PurchaseEquipment(product.id);

        purchaseSuccessful =
            result == PurchaseResult::SUCCESS;

        if (purchaseSuccessful)
        {
            merchantMessage =
                std::string(product.name) +
                " purchased successfully!";
        }
        else
        {
            merchantMessage =
                Merchant::ResultMessage(result);
        }

        return;
    }

    if (MerchantUI::ContinuePressed())
    {
        AdvanceLevel();
    }
}
