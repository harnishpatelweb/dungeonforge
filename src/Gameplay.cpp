#include "AudioManager.h"
#include "ParticleSystem.h"
#include "VisualEffects.h"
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

    Rectangle MerchantButton()
    {
        return Rectangle{635, 665, 245, 38};
    }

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

    Rectangle CompletionButton(int index)
    {
        return Rectangle{
            365.0f + index * 280.0f,
            490, 270, 52
        };
    }

    bool CompletionClicked(int index)
    {
        return CheckCollisionPointRec(
            GetMousePosition(),
            CompletionButton(index)
        ) && IsMouseButtonPressed(
            MOUSE_BUTTON_LEFT
        );
    }

    Rectangle VictoryButton(int index)
    {
        return Rectangle{
            315.0f + index * 330.0f,
            555, 320, 52
        };
    }

    bool VictoryClicked(int index)
    {
        return CheckCollisionPointRec(
            GetMousePosition(),
            VictoryButton(index)
        ) && IsMouseButtonPressed(
            MOUSE_BUTTON_LEFT
        );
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

bool Gameplay::StartNewAdventure()
{
    ProgressManager previousProgress = progress;

    progress.Reset();

    if (!progress.Save())
    {
        progress = previousProgress;
        return false;
    }

    Reset();

    return true;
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
    victoryMenuRequested = false;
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

    ParticleSystem::Reset();

    VisualEffects::Reset();
    VisualEffects::StartTransition();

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

bool Gameplay::IsVictory() const
{
    return levelComplete &&
        dungeon.GetLevel() == Config::TOTAL_LEVELS;
}

bool Gameplay::VictoryMenuRequested() const
{
    return victoryMenuRequested;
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

    if (IsVictory())
    {
        bool replay = VictoryClicked(0) ||
            IsKeyPressed(KEY_ENTER);

        bool menu = VictoryClicked(1) ||
            IsKeyPressed(KEY_ESCAPE);

        if (replay || menu)
        {
            if (!saveSuccessful)
            {
                saveSuccessful = progress.Save();

                if (!saveSuccessful)
                    return;
            }

            if (menu)
                victoryMenuRequested = true;
            else
                Reset();
        }

        return;
    }

    if (levelComplete)
    {
        bool visitMerchant =
            CompletionClicked(0) ||
            IsKeyPressed(KEY_B);

        bool nextLevel =
            CompletionClicked(1) ||
            IsKeyPressed(KEY_ENTER);

        if (visitMerchant || nextLevel)
        {
            if (!saveSuccessful)
            {
                saveSuccessful = progress.Save();

                if (!saveSuccessful)
                    return;
            }

            if (nextLevel)
            {
                AdvanceLevel();
            }
            else
            {
                merchantOpen = true;

                merchantMessage =
                    "Choose your equipment wisely.";

                purchaseSuccessful = false;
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

    if (player.IsAlive() &&
        (IsKeyPressed(KEY_B) ||
        (CheckCollisionPointRec(
            GetMousePosition(),
            MerchantButton()
        ) && IsMouseButtonPressed(
            MOUSE_BUTTON_LEFT
        ))))
    {
        merchantOpen = true;
        purchaseSuccessful = false;

        merchantMessage =
            "Combat paused - Shop safely.";

        return;
    }

    elapsedTime += deltaTime;

    ParticleSystem::Update(deltaTime);
    VisualEffects::Update(deltaTime);

    player.SetOnIce(
        hazards.IsOnIce(player.GetPosition())
    );

    auto previousAttackId = player.GetAttackId();

    player.Update(deltaTime, dungeon);

    if (player.GetAttackId() != previousAttackId)
    {
        AudioManager::Play(SoundEffect::SWORD);
    }

    int healthBeforeHazards = player.GetHealth();

    hazards.Update(deltaTime, player);

    if (player.GetHealth() < healthBeforeHazards)
    {
        AudioManager::Play(SoundEffect::HURT);

        ParticleSystem::PlayerHurt(
            player.GetPosition()
        );
    }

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

    int previousChests =
        items.GetChestsOpened();

    int previousItemGold = items.GetCoins();
    int previousItemHealth = player.GetHealth();
    bool previouslyHadKey = items.HasKey();

    items.Update(
        deltaTime,
        player,
        dungeon,
        enemiesDefeated
    );

    if (items.GetChestsOpened() > previousChests)
    {
        AudioManager::Play(
            SoundEffect::CHEST
        );

        ParticleSystem::Burst(
            player.GetPosition(),
            Color{255, 215, 125, 255},
            30, 110, 0.9f, 4
        );
    }

    if (items.GetCoins() > previousItemGold)
    {
        AudioManager::Play(SoundEffect::COIN);

        ParticleSystem::GoldCollected(
            player.GetPosition()
        );
    }

    if (player.GetHealth() > previousItemHealth)
    {
        AudioManager::Play(SoundEffect::HEAL);

        ParticleSystem::Healing(
            player.GetPosition()
        );
    }

    if (!previouslyHadKey && items.HasKey())
    {
        AudioManager::Play(SoundEffect::UNLOCK);

        ParticleSystem::KeyCollected(
            player.GetPosition()
        );
    }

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
        objective = combat.IsBossAlive()
            ? "Defeat The Fallen King and his guards"
            : "Defeat all enemies to reveal the dungeon key";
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

    if (!levelComplete && player.IsAlive())
    {
        UI::Button(
            MerchantButton(),
            "Merchant [B]",
            CheckCollisionPointRec(
                GetMousePosition(),
                MerchantButton()
            )
        );
    }

    LevelSelector::Draw(
        dungeon.GetLevel(),
        progress.GetHighestUnlocked(),
        progress.GetHighestCompleted()
    );
}

void Gameplay::DrawCompletionOverlay() const
{
    if (IsVictory())
    {
        Color gold = Theme::ACCENT_GOLD;
        Color light = Theme::GOLD_LIGHT;

        float time = static_cast<float>(GetTime());

        DrawRectangle(
            0, 0,
            Config::SCREEN_WIDTH,
            Config::SCREEN_HEIGHT,
            Fade(BLACK, 0.90f)
        );

        UI::DrawPanel(
            Rectangle{270, 25, 740, 670},
            0.98f
        );

        // Animated golden particles.
        for (int i = 0; i < 42; ++i)
        {
            float x = 285 +
                Noise(i, 17) * 710;

            float y = 40 + std::fmod(
                Noise(i, 31) * 630 +
                time * (12 + i % 5),
                630.0f
            );

            float alpha = 0.18f +
                0.18f * std::sin(
                    time * 2.0f + i
                );

            DrawCircleV(
                Vector2{x, y},
                1.0f + Noise(i, 12) * 1.5f,
                Fade(gold, alpha)
            );
        }

        // Soft golden crown glow.
        DrawCircleGradient(
            Vector2{640, 110},
            135,
            Fade(gold, 0.20f),
            BLANK
        );

        // Decorative laurel branches.
        for (int side : {-1, 1})
        {
            Vector2 previous{
                640.0f + side * 75.0f,
                158
            };

            for (int i = 0; i < 7; ++i)
            {
                float x = 640.0f +
                    side * (75 + i * 9 - i * i * 0.6f);

                float y = 158.0f - i * 14;

                Vector2 current{x, y};

                DrawLineEx(
                    previous, current,
                    2, Fade(gold, 0.75f)
                );

                DrawEllipse(
                    static_cast<int>(x + side * 8),
                    static_cast<int>(y - 4),
                    5, 9,
                    Fade(gold, 0.85f)
                );

                previous = current;
            }
        }

        // Royal crown.
        DrawRectangleRec(
            Rectangle{580, 100, 120, 36},
            gold
        );

        DrawTriangle(
            Vector2{580, 108},
            Vector2{620, 108},
            Vector2{575, 62},
            gold
        );

        DrawTriangle(
            Vector2{600, 108},
            Vector2{680, 108},
            Vector2{640, 42},
            gold
        );

        DrawTriangle(
            Vector2{660, 108},
            Vector2{700, 108},
            Vector2{705, 62},
            gold
        );

        DrawRectangleRounded(
            Rectangle{578, 130, 124, 15},
            0.25f, 6, light
        );

        DrawPoly(
            Vector2{640, 112},
            4, 13, 0, light
        );

        DrawPoly(
            Vector2{640, 112},
            4, 9, 0,
            Color{160, 35, 45, 255}
        );

        // Crown highlights.
        for (float x : {575.0f, 640.0f, 705.0f})
        {
            DrawCircleV(
                Vector2{x, x == 640 ? 42.0f : 62.0f},
                4, light
            );
        }

        UI::DrawHeading(
            "VICTORY",
            640, 170, 54, gold
        );

        FontManager::DrawCentered(
            "The King Has Fallen",
            640, 235, 28, light, true
        );

        FontManager::DrawCentered(
            "The darkness has been conquered.",
            640, 273, 20,
            Theme::TEXT_PRIMARY
        );

        FontManager::DrawCentered(
            "Your legend will live on.",
            640, 300, 18,
            Theme::TEXT_SECONDARY
        );

        UI::DrawDecorativeLine(
            640, 333, 580
        );

        const char* labels[] = {
            "Final Enemies Defeated",
            "Gold Earned",
            "Health Remaining",
            "Chambers Unlocked"
        };

        std::string values[] = {
            TextFormat(
                "%d / %d",
                combat.GetTotalEnemies() -
                    combat.GetRemainingEnemies(),
                combat.GetTotalEnemies()
            ),
            TextFormat(
                "%d Gold",
                GetLevelCoins()
            ),
            TextFormat(
                "%d / %d HP",
                player.GetHealth(),
                player.GetMaxHealth()
            ),
            TextFormat(
                "%02d / %02d",
                progress.GetHighestUnlocked(),
                Config::TOTAL_LEVELS
            )
        };

        for (int i = 0; i < 4; ++i)
        {
            float x = 315 + (i % 2) * 330;
            float y = 350 + (i / 2) * 80;

            Rectangle card{x, y, 320, 70};

            DrawRectangleRec(
                card,
                Color{17, 21, 30, 255}
            );

            DrawRectangleLinesEx(
                card, 1, Theme::GOLD_DARK
            );

            FontManager::DrawCentered(
                labels[i],
                x + 160, y + 8, 16,
                Theme::TEXT_SECONDARY
            );

            FontManager::DrawCentered(
                values[i].c_str(),
                x + 160, y + 31, 24,
                i == 2 ? Theme::SUCCESS : gold
            );
        }

        FontManager::DrawCentered(
            TextFormat(
                "Remaining gold: %d",
                GetTotalCoins()
            ),
            640, 515, 20, light
        );

        bool menuHovered = CheckCollisionPointRec(
            GetMousePosition(),
            VictoryButton(1)
        );

        UI::Button(
            VictoryButton(0),
            saveSuccessful
                ? "Play Again"
                : "Retry Save",
            !menuHovered
        );

        UI::Button(
            VictoryButton(1),
            "Main Menu",
            menuHovered
        );

        FontManager::DrawCentered(
            saveSuccessful
                ? "Final chamber conquered - Progress saved"
                : "Progress could not be saved - Retry",
            640, 625, 17,
            saveSuccessful
                ? Theme::SUCCESS
                : Theme::DANGER
        );

        FontManager::DrawCentered(
            "Enter to Play Again | Esc for Main Menu",
            640, 658, 15,
            Theme::TEXT_SECONDARY
        );

        return;
    }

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

    bool merchantHovered =
        CheckCollisionPointRec(
            GetMousePosition(),
            CompletionButton(0)
        );

    UI::Button(
        CompletionButton(0),
        "Visit Merchant",
        merchantHovered
    );

    UI::Button(
        CompletionButton(1),
        "Next Level",
        !merchantHovered
    );

    FontManager::DrawCentered(
        saveSuccessful
            ? "Progress saved | B: Merchant | Enter: Next Level"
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
            MerchantAccessLevel(),
            GetTotalCoins(),
            player.GetHealth(),
            player.GetEquipment(),
            merchantMessage.c_str(),
            purchaseSuccessful,
            !levelComplete
        );

        return;
    }

    BeginMode2D(
        VisualEffects::GetCamera()
    );

    DrawDungeon();

    items.Draw();

    player.Draw();
    combat.Draw();

    ParticleSystem::Draw();

    items.DrawInteractionPrompt(
        player,
        dungeon
    );

    DrawExitPrompt();

    hazards.DrawDarkness(
        player.GetPosition()
    );

    EndMode2D();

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

    if (combat.HasBoss())
        combat.DrawBossHUD();

    DrawFooter();

    VisualEffects::DrawTransition();

    if (!levelComplete &&
        player.IsAlive() &&
        !LevelSelector::IsOpen())
    {
        InputManager::DrawTouchControls();
    }

    if (levelComplete)
    {
        DrawCompletionOverlay();
    }
}


PurchaseResult Gameplay::PurchaseEquipment(
    ShopItem item)
{
    if (!merchantOpen || !player.IsAlive())
        return PurchaseResult::INVALID_ITEM;

    if (levelComplete && !saveSuccessful)
        return PurchaseResult::INVALID_ITEM;

    int gold = GetTotalCoins();
    int previousGold = gold;

    int health = player.GetHealth();

    Equipment equipment =
        player.GetEquipment();

    PurchaseResult result = Merchant::Purchase(
        item,
        MerchantAccessLevel(),
        gold,
        health,
        equipment
    );

    if (result != PurchaseResult::SUCCESS)
        return result;

    goldSpent += previousGold - gold;

    AudioManager::Play(SoundEffect::PURCHASE);

    if (item == ShopItem::HEALTH_POTION ||
        item == ShopItem::GREATER_HEALING ||
        item == ShopItem::VITALITY)
    {
        AudioManager::Play(SoundEffect::HEAL);

        ParticleSystem::Healing(
            player.GetPosition()
        );
    }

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

    if (MerchantUI::ContinuePressed() ||
        (!levelComplete && IsKeyPressed(KEY_B)))
    {
        if (levelComplete)
        {
            AdvanceLevel();
        }
        else
        {
            merchantOpen = false;
        }
    }
}


int Gameplay::MerchantAccessLevel() const
{
    return std::max(
        1,
        dungeon.GetLevel() -
            (levelComplete ? 0 : 1)
    );
}
