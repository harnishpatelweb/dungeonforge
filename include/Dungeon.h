#pragma once

#include "raylib.h"

#include <vector>

enum class ObstacleType
{
    WALL,
    PILLAR,
    CRATE,
    BARREL
};

struct Obstacle
{
    Rectangle bounds;
    ObstacleType type;
};

class Dungeon
{
public:
    Dungeon();

    void LoadLevel(int level);
    void Draw(float elapsedTime) const;

    bool Collides(Rectangle bounds) const;

    int GetLevel() const;
    const char* GetName() const;

    Vector2 GetSpawnPosition() const;
    Rectangle GetExitBounds() const;
    Rectangle GetArena() const;

    const std::vector<Obstacle>&
        GetObstacles() const;

    void SetExitUnlocked(bool unlocked);
    bool IsExitUnlocked() const;

private:
    int currentLevel;
    Rectangle arena;
    Rectangle exitBounds;
    Vector2 spawnPosition;

    bool exitUnlocked;

    std::vector<Obstacle> obstacles;

    void BuildLevelOne();
    void BuildLevelTwo();
    void BuildLevelThree();
    void BuildLevelFour();
    void BuildLevelFive();
    void BuildLevelSix();
    void BuildLevelSeven();
    void BuildLevelEight();

    void AddObstacle(
        float x,
        float y,
        float width,
        float height,
        ObstacleType type
    );

    void DrawObstacle(
        const Obstacle& obstacle
    ) const;

    void DrawWall(Rectangle bounds) const;
    void DrawPillar(Rectangle bounds) const;
    void DrawCrate(Rectangle bounds) const;
    void DrawBarrel(Rectangle bounds) const;

    void DrawExit(float elapsedTime) const;
};
