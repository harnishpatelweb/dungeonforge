#pragma once

#include "Item.h"
#include "raylib.h"

#include <vector>
#include <string>

class Player;
class Dungeon;

class ItemSystem
{
public:
    ItemSystem();

    void Reset(const Dungeon& dungeon);

    void Update(
        float deltaTime,
        Player& player,
        const Dungeon& dungeon,
        bool enemiesDefeated
    );

    void Draw() const;

    void DrawInteractionPrompt(
        const Player& player,
        const Dungeon& dungeon
    ) const;

    int GetCoins() const;
    int GetPotionsCollected() const;
    int GetChestsOpened() const;

    bool HasKey() const;
    bool IsKeySpawned() const;

private:
    std::vector<Item> items;

    int coins;
    int potionsCollected;
    int chestsOpened;

    bool hasKey;
    bool keySpawned;

    std::string notification;
    Color notificationColor;
    float notificationTimer;

    void Spawn(
        ItemType type,
        Vector2 position,
        int value,
        const Dungeon& dungeon
    );

    void SpawnKey(const Dungeon& dungeon);

    void CollectItem(
        Item& item,
        Player& player
    );

    void Notify(
        const std::string& message,
        Color color
    );

    bool CanInteract(
        Vector2 start,
        Vector2 end,
        const Dungeon& dungeon
    ) const;
};
