#include "Merchant.h"

#include <algorithm>

namespace
{
    constexpr std::array<ShopProduct, 8> PRODUCTS{{
        {
            ShopItem::HEALTH_POTION,
            "Health Potion",
            "Restore 25 HP",
            25, 1
        },
        {
            ShopItem::GREATER_HEALING,
            "Greater Healing",
            "Restore 50 HP",
            45, 1
        },
        {
            ShopItem::STEEL_SWORD,
            "Steel Sword",
            "+5 attack damage",
            100, 1
        },
        {
            ShopItem::REINFORCED_ARMOR,
            "Reinforced Armor",
            "15% damage reduction",
            120, 2
        },
        {
            ShopItem::VITALITY,
            "Vitality Upgrade",
            "+20 maximum HP",
            150, 2
        },
        {
            ShopItem::SWIFT_BOOTS,
            "Swift Boots",
            "+10% movement speed",
            80, 1
        },
        {
            ShopItem::ENCHANTED_SWORD,
            "Enchanted Sword",
            "+15 total attack damage",
            250, 4
        },
        {
            ShopItem::LEGENDARY_ARMOR,
            "Legendary Armor",
            "30% total damage reduction",
            300, 5
        }
    }};

    const ShopProduct* FindProduct(ShopItem item)
    {
        for (const auto& product : PRODUCTS)
        {
            if (product.id == item)
                return &product;
        }

        return nullptr;
    }
}

namespace Merchant
{
    const std::array<ShopProduct, 8>& Catalog()
    {
        return PRODUCTS;
    }

    PurchaseResult CanPurchase(
        ShopItem item,
        int completedLevel,
        int gold,
        int health,
        const Equipment& equipment)
    {
        const ShopProduct* product =
            FindProduct(item);

        if (product == nullptr || health <= 0)
            return PurchaseResult::INVALID_ITEM;

        if (completedLevel < product->requiredLevel)
            return PurchaseResult::LOCKED;

        switch (item)
        {
            case ShopItem::HEALTH_POTION:
            case ShopItem::GREATER_HEALING:

                if (health >= equipment.MaxHealth())
                    return PurchaseResult::FULL_HEALTH;

                break;

            case ShopItem::STEEL_SWORD:

                if (equipment.sword != SwordTier::BASIC)
                    return PurchaseResult::ALREADY_OWNED;

                break;

            case ShopItem::ENCHANTED_SWORD:

                if (equipment.sword == SwordTier::ENCHANTED)
                    return PurchaseResult::ALREADY_OWNED;

                break;

            case ShopItem::REINFORCED_ARMOR:

                if (equipment.armor != ArmorTier::BASIC)
                    return PurchaseResult::ALREADY_OWNED;

                break;

            case ShopItem::LEGENDARY_ARMOR:

                if (equipment.armor == ArmorTier::LEGENDARY)
                    return PurchaseResult::ALREADY_OWNED;

                break;

            case ShopItem::VITALITY:

                if (equipment.vitality)
                    return PurchaseResult::ALREADY_OWNED;

                break;

            case ShopItem::SWIFT_BOOTS:

                if (equipment.swiftBoots)
                    return PurchaseResult::ALREADY_OWNED;

                break;
        }

        if (gold < product->price)
            return PurchaseResult::INSUFFICIENT_GOLD;

        return PurchaseResult::SUCCESS;
    }

    PurchaseResult Purchase(
        ShopItem item,
        int completedLevel,
        int& gold,
        int& health,
        Equipment& equipment)
    {
        PurchaseResult result = CanPurchase(
            item,
            completedLevel,
            gold,
            health,
            equipment
        );

        if (result != PurchaseResult::SUCCESS)
            return result;

        const ShopProduct* product =
            FindProduct(item);

        gold -= product->price;

        switch (item)
        {
            case ShopItem::HEALTH_POTION:

                health = std::min(
                    health + 25,
                    equipment.MaxHealth()
                );

                break;

            case ShopItem::GREATER_HEALING:

                health = std::min(
                    health + 50,
                    equipment.MaxHealth()
                );

                break;

            case ShopItem::STEEL_SWORD:

                equipment.sword = SwordTier::STEEL;
                break;

            case ShopItem::ENCHANTED_SWORD:

                equipment.sword = SwordTier::ENCHANTED;
                break;

            case ShopItem::REINFORCED_ARMOR:

                equipment.armor = ArmorTier::REINFORCED;
                break;

            case ShopItem::LEGENDARY_ARMOR:

                equipment.armor = ArmorTier::LEGENDARY;
                break;

            case ShopItem::VITALITY:

                equipment.vitality = true;

                health = std::min(
                    health + 20,
                    equipment.MaxHealth()
                );

                break;

            case ShopItem::SWIFT_BOOTS:

                equipment.swiftBoots = true;
                break;
        }

        return PurchaseResult::SUCCESS;
    }

    const char* ResultMessage(
        PurchaseResult result)
    {
        switch (result)
        {
            case PurchaseResult::SUCCESS:
                return "Purchase successful";

            case PurchaseResult::INSUFFICIENT_GOLD:
                return "Not enough gold";

            case PurchaseResult::LOCKED:
                return "Complete more chambers";

            case PurchaseResult::ALREADY_OWNED:
                return "Owned or superseded";

            case PurchaseResult::FULL_HEALTH:
                return "Health is already full";

            default:
                return "Purchase unavailable";
        }
    }
}
