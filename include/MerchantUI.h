#pragma once

#include "Merchant.h"
#include "raylib.h"

namespace MerchantUI
{
    Rectangle ProductButton(int index);
    Rectangle ContinueButton();

    int GetClickedProduct();
    bool ContinuePressed();

    void Draw(
        int completedLevel,
        int gold,
        int health,
        const Equipment& equipment,
        const char* message,
        bool purchaseSuccessful,
        bool duringCombat
    );
}
