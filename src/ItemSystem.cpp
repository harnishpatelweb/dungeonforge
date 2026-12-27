#include "InputManager.h"
#include "ItemSystem.h"
#include "Player.h"
#include "Dungeon.h"
#include "Config.h"
#include "Theme.h"
#include "FontManager.h"

#include <algorithm>
#include <cmath>
#include <limits>

ItemSystem::ItemSystem()
    : coins(0),
      potionsCollected(0),
      chestsOpened(0),
      hasKey(false),
      keySpawned(false),
      notificationColor(WHITE),
      notificationTimer(0.0f)
{
}

void ItemSystem::Spawn(
    ItemType type,
    Vector2 position,
    int value,
    const Dungeon& dungeon)
{
    Item item(type, position, value);

    Rectangle bounds = item.GetBounds();
    Rectangle arena = dungeon.GetArena();

    if (bounds.x < arena.x ||
        bounds.y < arena.y ||
        bounds.x + bounds.width >
            arena.x + arena.width ||
        bounds.y + bounds.height >
            arena.y + arena.height ||
        dungeon.Collides(bounds))
    {
        return;
    }

    for (const Item& existing : items)
    {
        if (CheckCollisionRecs(
                bounds,
                existing.GetBounds()))
        {
            return;
        }
    }

    items.push_back(item);
}

void ItemSystem::Reset(
    const Dungeon& dungeon)
{
    items.clear();

    coins = 0;
    potionsCollected = 0;
    chestsOpened = 0;

    hasKey = false;
    keySpawned = false;

    notification.clear();
    notificationTimer = 0.0f;

    switch (dungeon.GetLevel())
    {
        case 1:
            Spawn(
                ItemType::HEALTH_POTION,
                Vector2{180, 420},
                Config::POTION_HEAL_AMOUNT,
                dungeon
            );

            Spawn(
                ItemType::HEALTH_POTION,
                Vector2{1100, 420},
                Config::POTION_HEAL_AMOUNT,
                dungeon
            );

            Spawn(
                ItemType::COIN,
                Vector2{350, 350},
                Config::COIN_PICKUP_VALUE,
                dungeon
            );

            Spawn(
                ItemType::COIN,
                Vector2{930, 350},
                Config::COIN_PICKUP_VALUE,
                dungeon
            );

            Spawn(
                ItemType::COIN,
                Vector2{640, 350},
                Config::COIN_PICKUP_VALUE,
                dungeon
            );

            Spawn(
                ItemType::TREASURE_CHEST,
                Vector2{640, 210},
                Config::CHEST_COIN_REWARD,
                dungeon
            );
            break;

        case 2:
            Spawn(
                ItemType::HEALTH_POTION,
                Vector2{400, 380},
                Config::POTION_HEAL_AMOUNT,
                dungeon
            );

            Spawn(
                ItemType::HEALTH_POTION,
                Vector2{850, 530},
                Config::POTION_HEAL_AMOUNT,
                dungeon
            );

            Spawn(
                ItemType::COIN,
                Vector2{190, 260},
                Config::COIN_PICKUP_VALUE,
                dungeon
            );

            Spawn(
                ItemType::COIN,
                Vector2{400, 550},
                Config::COIN_PICKUP_VALUE,
                dungeon
            );

            Spawn(
                ItemType::COIN,
                Vector2{640, 350},
                Config::COIN_PICKUP_VALUE,
                dungeon
            );

            Spawn(
                ItemType::COIN,
                Vector2{1100, 400},
                Config::COIN_PICKUP_VALUE,
                dungeon
            );

            Spawn(
                ItemType::TREASURE_CHEST,
                Vector2{1140, 230},
                Config::CHEST_COIN_REWARD,
                dungeon
            );
            break;

        case 3:
            Spawn(
                ItemType::HEALTH_POTION,
                Vector2{200, 390},
                Config::POTION_HEAL_AMOUNT,
                dungeon
            );

            Spawn(
                ItemType::HEALTH_POTION,
                Vector2{1080, 390},
                Config::POTION_HEAL_AMOUNT,
                dungeon
            );

            Spawn(
                ItemType::HEALTH_POTION,
                Vector2{640, 470},
                Config::POTION_HEAL_AMOUNT,
                dungeon
            );

            Spawn(
                ItemType::COIN,
                Vector2{460, 350},
                Config::COIN_PICKUP_VALUE,
                dungeon
            );

            Spawn(
                ItemType::COIN,
                Vector2{820, 350},
                Config::COIN_PICKUP_VALUE,
                dungeon
            );

            Spawn(
                ItemType::COIN,
                Vector2{640, 300},
                Config::COIN_PICKUP_VALUE,
                dungeon
            );

            Spawn(
                ItemType::TREASURE_CHEST,
                Vector2{640, 220},
                Config::CHEST_COIN_REWARD,
                dungeon
            );
            break;
    }
}

void ItemSystem::SpawnKey(
    const Dungeon& dungeon)
{
    if (keySpawned)
        return;

    Rectangle exit = dungeon.GetExitBounds();

    Vector2 keyPosition{
        exit.x + exit.width / 2.0f,
        exit.y + exit.height + 85.0f
    };

    std::size_t previousCount = items.size();

    Spawn(
        ItemType::DUNGEON_KEY,
        keyPosition,
        1,
        dungeon
    );

    // Fallback positions if the preferred
    // key position is occupied.
    if (items.size() == previousCount)
    {
        Rectangle arena = dungeon.GetArena();

        for (float y = arena.y + 80;
             y < arena.y + arena.height - 40 &&
             items.size() == previousCount;
             y += 40)
        {
            for (float x = arena.x + 40;
                 x < arena.x + arena.width - 40 &&
                 items.size() == previousCount;
                 x += 40)
            {
                Spawn(
                    ItemType::DUNGEON_KEY,
                    Vector2{x, y},
                    1,
                    dungeon
                );
            }
        }
    }

    if (items.size() > previousCount)
    {
        keySpawned = true;

        Notify(
            "All enemies defeated! Find the golden key.",
            Theme::GOLD_LIGHT
        );
    }
}

bool ItemSystem::CanInteract(
    Vector2 start,
    Vector2 end,
    const Dungeon& dungeon) const
{
    for (const Obstacle& obstacle :
         dungeon.GetObstacles())
    {
        Rectangle b = obstacle.bounds;

        if (CheckCollisionPointRec(start, b) ||
            CheckCollisionPointRec(end, b))
        {
            return false;
        }

        Vector2 corners[] = {
            {b.x, b.y},
            {b.x + b.width, b.y},
            {b.x + b.width, b.y + b.height},
            {b.x, b.y + b.height}
        };

        for (int i = 0; i < 4; ++i)
        {
            if (CheckCollisionLines(
                    start,
                    end,
                    corners[i],
                    corners[(i + 1) % 4],
                    nullptr))
            {
                return false;
            }
        }
    }

    return true;
}

void ItemSystem::CollectItem(
    Item& item,
    Player& player)
{
    if (item.IsCollected())
        return;

    switch (item.GetType())
    {
        case ItemType::HEALTH_POTION:
        {
            if (player.GetHealth() >=
                player.GetMaxHealth())
            {
                return;
            }

            int previousHealth =
                player.GetHealth();

            player.Heal(item.GetValue());

            int restored =
                player.GetHealth() -
                previousHealth;

            if (restored <= 0)
                return;

            ++potionsCollected;

            Notify(
                "Health restored +" +
                    std::to_string(restored) +
                    " HP",
                Theme::SUCCESS
            );

            break;
        }

        case ItemType::COIN:
            coins += item.GetValue();

            Notify(
                "+" +
                    std::to_string(item.GetValue()) +
                    " gold collected",
                Theme::GOLD_LIGHT
            );
            break;

        case ItemType::DUNGEON_KEY:
            hasKey = true;

            Notify(
                "Dungeon key acquired!",
                Theme::GOLD_LIGHT
            );
            break;

        case ItemType::TREASURE_CHEST:
            coins += item.GetValue();

            ++chestsOpened;

            Notify(
                "Treasure discovered! +" +
                    std::to_string(item.GetValue()) +
                    " gold",
                Theme::GOLD_LIGHT
            );
            break;
    }

    item.Collect();
}

void ItemSystem::Notify(
    const std::string& message,
    Color color)
{
    notification = message;
    notificationColor = color;
    notificationTimer = 2.5f;
}

void ItemSystem::Update(
    float deltaTime,
    Player& player,
    const Dungeon& dungeon,
    bool enemiesDefeated)
{
    deltaTime = std::clamp(
        deltaTime, 0.0f, 0.05f
    );

    notificationTimer = std::max(
        0.0f,
        notificationTimer - deltaTime
    );

    for (Item& item : items)
    {
        item.Update(deltaTime);
    }

    if (!player.IsAlive())
        return;

    if (enemiesDefeated && !keySpawned)
    {
        SpawnKey(dungeon);
    }

    Vector2 playerPosition =
        player.GetPosition();

    Item* nearestChest = nullptr;

    float nearestDistance =
        std::numeric_limits<float>::max();

    for (Item& item : items)
    {
        if (item.IsCollected())
            continue;

        if (item.GetType() ==
            ItemType::TREASURE_CHEST)
        {
            if (!item.IsNear(
                    playerPosition,
                    Config::INTERACTION_RADIUS))
            {
                continue;
            }

            if (!CanInteract(
                    playerPosition,
                    item.GetPosition(),
                    dungeon))
            {
                continue;
            }

            Vector2 p = item.GetPosition();

            float dx = p.x - playerPosition.x;
            float dy = p.y - playerPosition.y;

            float distance = dx * dx + dy * dy;

            if (distance < nearestDistance)
            {
                nearestDistance = distance;
                nearestChest = &item;
            }
        }
        else
        {
            if (item.IsNear(
                    playerPosition,
                    Config::ITEM_PICKUP_RADIUS) &&
                CanInteract(
                    playerPosition,
                    item.GetPosition(),
                    dungeon))
            {
                CollectItem(item, player);
            }
        }
    }

    if (nearestChest != nullptr &&
        InputManager::InteractPressed())
    {
        CollectItem(*nearestChest, player);
    }
}

void ItemSystem::Draw() const
{
    for (const Item& item : items)
    {
        item.Draw();
    }

    if (notificationTimer > 0.0f)
    {
        float opacity = std::min(
            1.0f,
            notificationTimer * 2.0f
        );

        float width =
            FontManager::Measure(
                notification.c_str(), 19
            ) + 40.0f;

        Rectangle panel{
            640.0f - width / 2.0f,
            580.0f,
            width,
            34.0f
        };

        DrawRectangleRounded(
            panel,
            0.2f,
            6,
            Fade(Theme::BACKGROUND,
                 opacity * 0.92f)
        );

        DrawRectangleLinesEx(
            panel,
            1.0f,
            Fade(Theme::GOLD_DARK, opacity)
        );

        FontManager::DrawCentered(
            notification.c_str(),
            640,
            587,
            19,
            Fade(notificationColor, opacity)
        );
    }
}

void ItemSystem::DrawInteractionPrompt(
    const Player& player,
    const Dungeon& dungeon) const
{
    if (!player.IsAlive())
        return;

    const Item* nearest = nullptr;

    float bestDistance =
        std::numeric_limits<float>::max();

    for (const Item& item : items)
    {
        if (item.IsCollected() ||
            item.GetType() !=
                ItemType::TREASURE_CHEST)
        {
            continue;
        }

        if (!item.IsNear(
                player.GetPosition(),
                Config::INTERACTION_RADIUS))
        {
            continue;
        }

        if (!CanInteract(
                player.GetPosition(),
                item.GetPosition(),
                dungeon))
        {
            continue;
        }

        Vector2 p = item.GetPosition();
        Vector2 q = player.GetPosition();

        float dx = p.x - q.x;
        float dy = p.y - q.y;

        float distance = dx * dx + dy * dy;

        if (distance < bestDistance)
        {
            bestDistance = distance;
            nearest = &item;
        }
    }

    if (nearest != nullptr)
    {
        Vector2 position =
            nearest->GetPosition();

        Rectangle panel{
            position.x - 100,
            position.y - 65,
            200,
            30
        };

        DrawRectangleRounded(
            panel,
            0.2f,
            6,
            Fade(Theme::BACKGROUND, 0.94f)
        );

        DrawRectangleLinesEx(
            panel,
            1,
            Theme::GOLD_DARK
        );

        FontManager::DrawCentered(
            "[E] Open Treasure Chest",
            position.x,
            position.y - 59,
            16,
            Theme::GOLD_LIGHT
        );
    }
}

int ItemSystem::GetCoins() const
{
    return coins;
}

int ItemSystem::GetPotionsCollected() const
{
    return potionsCollected;
}

int ItemSystem::GetChestsOpened() const
{
    return chestsOpened;
}

bool ItemSystem::HasKey() const
{
    return hasKey;
}

bool ItemSystem::IsKeySpawned() const
{
    return keySpawned;
}
