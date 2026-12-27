#include "MerchantUI.h"
#include "FontManager.h"
#include "Theme.h"
#include "Config.h"
#include "UI.h"

#include <algorithm>

namespace
{
    Rectangle ProductCard(int index)
    {
        return Rectangle{
            70.0f + (index % 4) * 288.0f,
            175.0f + (index / 4) * 190.0f,
            276.0f,
            178.0f
        };
    }

    bool Clicked(Rectangle bounds)
    {
        return CheckCollisionPointRec(
            GetMousePosition(), bounds
        ) && IsMouseButtonPressed(
            MOUSE_BUTTON_LEFT
        );
    }

    void DrawProductIcon(
        ShopItem item,
        Vector2 p,
        bool locked)
    {
        Color gold = Theme::ACCENT_GOLD;
        Color silver{190, 205, 220, 255};
        Color purple{178, 125, 245, 255};
        Color red{218, 65, 80, 255};

        float opacity = locked ? 0.65f : 1.0f;

        gold = Fade(gold, opacity);
        silver = Fade(silver, opacity);
        purple = Fade(purple, opacity);
        red = Fade(red, opacity);

        switch (item)
        {
            case ShopItem::HEALTH_POTION:
            case ShopItem::GREATER_HEALING:
            {
                float radius =
                    item == ShopItem::GREATER_HEALING
                    ? 21.0f : 17.0f;

                DrawCircleGradient(
                    p, 40,
                    Fade(red, 0.18f),
                    BLANK
                );

                DrawRectangleRec(
                    Rectangle{
                        p.x - 6, p.y - 26,
                        12, 15
                    },
                    red
                );

                DrawRectangleRounded(
                    Rectangle{
                        p.x - 9, p.y - 30,
                        18, 8
                    },
                    0.2f, 4, gold
                );

                DrawCircleV(p, radius, red);

                DrawCircleV(
                    Vector2{p.x - 7, p.y - 7},
                    4,
                    Fade(WHITE, opacity * 0.6f)
                );

                DrawRectangleRec(
                    Rectangle{
                        p.x - 9, p.y - 2,
                        18, 4
                    },
                    Fade(WHITE, opacity)
                );

                DrawRectangleRec(
                    Rectangle{
                        p.x - 2, p.y - 9,
                        4, 18
                    },
                    Fade(WHITE, opacity)
                );

                break;
            }

            case ShopItem::STEEL_SWORD:
            case ShopItem::ENCHANTED_SWORD:
            {
                bool enchanted =
                    item == ShopItem::ENCHANTED_SWORD;

                Color blade =
                    enchanted ? purple : silver;

                Vector2 hand{p.x - 17, p.y + 20};
                Vector2 tip{p.x + 22, p.y - 24};

                if (enchanted)
                {
                    DrawCircleGradient(
                        p, 48,
                        Fade(purple, 0.25f),
                        BLANK
                    );
                }

                DrawLineEx(
                    hand, tip, 13,
                    Fade(BLACK, opacity)
                );

                DrawLineEx(
                    hand, tip, 8, blade
                );

                DrawLineEx(
                    Vector2{p.x - 26, p.y + 7},
                    Vector2{p.x - 7, p.y + 26},
                    7, gold
                );

                DrawLineEx(
                    hand,
                    Vector2{p.x - 27, p.y + 31},
                    6,
                    Fade(BROWN, opacity)
                );

                break;
            }

            case ShopItem::REINFORCED_ARMOR:
            case ShopItem::LEGENDARY_ARMOR:
            {
                Color metal =
                    item == ShopItem::LEGENDARY_ARMOR
                    ? gold : silver;

                DrawTriangle(
                    Vector2{p.x - 24, p.y - 24},
                    Vector2{p.x, p.y + 29},
                    Vector2{p.x + 24, p.y - 24},
                    metal
                );

                DrawRectangleRounded(
                    Rectangle{
                        p.x - 24, p.y - 24,
                        48, 28
                    },
                    0.2f, 6, metal
                );

                DrawPoly(
                    p, 4, 13, 0,
                    Fade(Theme::BACKGROUND, opacity)
                );

                DrawPoly(p, 4, 8, 0, gold);

                break;
            }

            case ShopItem::VITALITY:
            {
                DrawCircleV(
                    Vector2{p.x - 12, p.y - 8},
                    15, red
                );

                DrawCircleV(
                    Vector2{p.x + 12, p.y - 8},
                    15, red
                );

                DrawTriangle(
                    Vector2{p.x - 26, p.y - 3},
                    Vector2{p.x, p.y + 28},
                    Vector2{p.x + 26, p.y - 3},
                    red
                );

                DrawLineEx(
                    Vector2{p.x - 8, p.y},
                    Vector2{p.x + 8, p.y},
                    4, Fade(WHITE, opacity)
                );

                DrawLineEx(
                    Vector2{p.x, p.y - 8},
                    Vector2{p.x, p.y + 8},
                    4, Fade(WHITE, opacity)
                );

                break;
            }

            case ShopItem::SWIFT_BOOTS:
            {
                Color leather =
                    Fade(
                        Color{147, 100, 55, 255},
                        opacity
                    );

                for (int i = 0; i < 2; ++i)
                {
                    float x = p.x - 25 + i * 27;

                    DrawRectangleRounded(
                        Rectangle{
                            x, p.y - 24, 19, 43
                        },
                        0.2f, 4, leather
                    );

                    DrawRectangleRounded(
                        Rectangle{
                            x, p.y + 9, 29, 15
                        },
                        0.3f, 4, leather
                    );

                    DrawRectangleRec(
                        Rectangle{
                            x, p.y - 17, 19, 5
                        },
                        gold
                    );
                }

                break;
            }
        }
    }

    const char* PurchaseLabel(
        const ShopProduct& product,
        PurchaseResult result)
    {
        switch (result)
        {
            case PurchaseResult::SUCCESS:
                return TextFormat(
                    "Buy - %d Gold",
                    product.price
                );

            case PurchaseResult::LOCKED:
                return TextFormat(
                    "Clear Level %02d",
                    product.requiredLevel
                );

            case PurchaseResult::ALREADY_OWNED:
                return "Owned / Superseded";

            case PurchaseResult::FULL_HEALTH:
                return "Full Health";

            case PurchaseResult::INSUFFICIENT_GOLD:
                return TextFormat(
                    "%d Gold Required",
                    product.price
                );

            default:
                return "Unavailable";
        }
    }
}

namespace MerchantUI
{
    Rectangle ProductButton(int index)
    {
        Rectangle card = ProductCard(index);

        return Rectangle{
            card.x + 14,
            card.y + 132,
            card.width - 28,
            34
        };
    }

    Rectangle ContinueButton()
    {
        return Rectangle{
            465, 640, 350, 44
        };
    }

    int GetClickedProduct()
    {
        for (int i = 0; i < 8; ++i)
        {
            if (Clicked(ProductButton(i)))
                return i;
        }

        return -1;
    }

    bool ContinuePressed()
    {
        return Clicked(ContinueButton()) ||
               IsKeyPressed(KEY_ENTER);
    }

    void Draw(
        int completedLevel,
        int gold,
        int health,
        const Equipment& equipment,
        const char* message,
        bool purchaseSuccessful,
        bool duringCombat)
    {
        DrawRectangleGradientV(
            0, 0,
            Config::SCREEN_WIDTH,
            Config::SCREEN_HEIGHT,
            Color{24, 27, 36, 255},
            Theme::BACKGROUND
        );

        DrawRectangleLinesEx(
            Rectangle{24, 20, 1232, 680},
            2, Theme::GOLD_DARK
        );

        UI::DrawHeading(
            "THE WANDERING MERCHANT",
            640, 30, 40,
            Theme::ACCENT_GOLD
        );

        FontManager::DrawCentered(
            duringCombat
                ? "Combat paused - Prepare for battle."
                : "Prepare yourself for the darkness ahead.",
            640, 84, 19,
            Theme::TEXT_SECONDARY
        );

        UI::DrawDecorativeLine(
            640, 115, 1050
        );

        FontManager::Draw(
            TextFormat("Available Gold: %d", gold),
            70, 135, 23,
            Theme::GOLD_LIGHT
        );

        FontManager::DrawCentered(
            TextFormat(
                "Health: %d / %d HP",
                health,
                equipment.MaxHealth()
            ),
            640, 135, 23,
            Theme::SUCCESS
        );

        FontManager::Draw(
            TextFormat(
                "Shop Tier: %02d",
                completedLevel
            ),
            960, 135, 20,
            Theme::TEXT_PRIMARY
        );

        const auto& catalog = Merchant::Catalog();

        for (int i = 0; i < 8; ++i)
        {
            const ShopProduct& product =
                catalog[i];

            Rectangle card = ProductCard(i);

            PurchaseResult result =
                Merchant::CanPurchase(
                    product.id,
                    completedLevel,
                    gold,
                    health,
                    equipment
                );

            bool available =
                result == PurchaseResult::SUCCESS;

            bool locked =
                result == PurchaseResult::LOCKED;

            DrawRectangleRec(
                card,
                Color{29, 34, 44, 255}
            );

            DrawRectangleLinesEx(
                card, 1.5f,
                locked
                    ? Color{145, 153, 168, 255}
                    : Theme::GOLD_DARK
            );

            DrawProductIcon(
                product.id,
                Vector2{
                    card.x + card.width / 2,
                    card.y + 43
                },
                locked
            );

            FontManager::DrawCentered(
                product.name,
                card.x + card.width / 2,
                card.y + 82,
                20,
                locked
                    ? Color{145, 153, 168, 255}
                    : Theme::TEXT_PRIMARY
            );

            FontManager::DrawCentered(
                product.description,
                card.x + card.width / 2,
                card.y + 108,
                16,
                Theme::TEXT_SECONDARY
            );

            Rectangle button =
                ProductButton(i);

            if (available)
            {
                UI::Button(
                    button,
                    PurchaseLabel(product, result),
                    CheckCollisionPointRec(
                        GetMousePosition(), button
                    )
                );
            }
            else
            {
                DrawRectangleRec(
                    button,
                    Color{36, 39, 47, 255}
                );

                DrawRectangleLinesEx(
                    button, 1,
                    Color{145, 153, 168, 255}
                );

                FontManager::DrawCentered(
                    PurchaseLabel(product, result),
                    button.x + button.width / 2,
                    button.y + 8,
                    16,
                    Color{145, 153, 168, 255}
                );
            }
        }

        UI::DrawDecorativeLine(
            640, 550, 1050
        );

        FontManager::DrawCentered(
            TextFormat(
                "Attack: %d",
                equipment.AttackDamage()
            ),
            205, 565, 20,
            Theme::GOLD_LIGHT
        );

        FontManager::DrawCentered(
            TextFormat(
                "Defense: %d%%",
                equipment.DamageReduction()
            ),
            495, 565, 20,
            Theme::GOLD_LIGHT
        );

        FontManager::DrawCentered(
            TextFormat(
                "Max Health: %d",
                equipment.MaxHealth()
            ),
            785, 565, 20,
            Theme::GOLD_LIGHT
        );

        FontManager::DrawCentered(
            TextFormat(
                "Speed: %.0f",
                equipment.MovementSpeed()
            ),
            1070, 565, 20,
            Theme::GOLD_LIGHT
        );

        FontManager::DrawCentered(
            message,
            640, 605, 18,
            purchaseSuccessful
                ? Theme::SUCCESS
                : Theme::GOLD_LIGHT
        );

        UI::Button(
            ContinueButton(),
            duringCombat
                ? "Return to Battle"
                : "Continue Adventure",
            CheckCollisionPointRec(
                GetMousePosition(),
                ContinueButton()
            )
        );
    }
}
