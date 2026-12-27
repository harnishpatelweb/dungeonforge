#pragma once

#include "raylib.h"

enum class ItemType
{
    HEALTH_POTION,
    COIN,
    DUNGEON_KEY,
    TREASURE_CHEST
};

class Item
{
public:
    Item(
        ItemType type,
        Vector2 position,
        int value = 0
    );

    void Update(float deltaTime);
    void Draw() const;

    void Collect();

    bool IsCollected() const;
    bool IsNear(Vector2 playerPosition,
                float radius = 55.0f) const;

    ItemType GetType() const;
    Vector2 GetPosition() const;
    Rectangle GetBounds() const;

    int GetValue() const;

private:
    ItemType type;
    Vector2 position;

    int value;
    bool collected;

    float animationTime;

    void DrawPotion() const;
    void DrawCoin() const;
    void DrawKey() const;
    void DrawChest() const;
};
