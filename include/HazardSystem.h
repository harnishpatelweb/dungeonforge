#pragma once

#include "raylib.h"
#include <vector>

class Player;
class Dungeon;

enum class HazardType
{
    POISON,
    ICE,
    FIRE
};

struct Hazard
{
    HazardType type;
    Rectangle bounds;
    float phaseOffset;
};

class HazardSystem
{
public:
    HazardSystem();

    void Reset(const Dungeon& dungeon);

    void Update(
        float deltaTime,
        Player& player
    );

    void Draw() const;

    void DrawDarkness(
        Vector2 playerPosition
    ) const;

    bool IsOnIce(Vector2 position) const;

    const char* GetWarning() const;

private:
    std::vector<Hazard> hazards;

    int currentLevel;

    float elapsedTime;
    float poisonTimer;
    float fireTimer;

    bool poisoned;
    bool burning;

    void Add(
        HazardType type,
        Rectangle bounds,
        float offset = 0.0f
    );

    float FirePhase(
        const Hazard& hazard
    ) const;

    void DrawPoison(
        const Hazard& hazard
    ) const;

    void DrawIce(
        const Hazard& hazard
    ) const;

    void DrawFire(
        const Hazard& hazard
    ) const;
};
