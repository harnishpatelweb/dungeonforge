#pragma once

#include "Equipment.h"

#include <array>

enum class ShopItem
{
    HEALTH_POTION,
    GREATER_HEALING,
    STEEL_SWORD,
    REINFORCED_ARMOR,
    VITALITY,
    SWIFT_BOOTS,
    ENCHANTED_SWORD,
    LEGENDARY_ARMOR
};

struct ShopProduct
{
    ShopItem id;
    const char* name;
    const char* description;
    int price;
    int requiredLevel;
};

enum class PurchaseResult
{
    SUCCESS,
    INSUFFICIENT_GOLD,
    LOCKED,
    ALREADY_OWNED,
    FULL_HEALTH,
    INVALID_ITEM
};

namespace Merchant
{
    const std::array<ShopProduct, 8>& Catalog();

    PurchaseResult CanPurchase(
        ShopItem item,
        int completedLevel,
        int gold,
        int health,
        const Equipment& equipment
    );

    PurchaseResult Purchase(
        ShopItem item,
        int completedLevel,
        int& gold,
        int& health,
        Equipment& equipment
    );

    const char* ResultMessage(
        PurchaseResult result
    );
}
