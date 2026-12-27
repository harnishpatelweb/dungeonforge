#include "Dungeon.h"
#include "LevelData.h"
#include "SpawnData.h"
#include "Config.h"

#include <iostream>
#include <vector>

namespace
{
    bool InsideArena(Rectangle bounds, Rectangle arena)
    {
        return bounds.x >= arena.x &&
               bounds.y >= arena.y &&
               bounds.x + bounds.width <=
                   arena.x + arena.width &&
               bounds.y + bounds.height <=
                   arena.y + arena.height;
    }
}

int main()
{
    Dungeon dungeon;

    int failures = 0;

    for (int level = 1;
         level <= Config::TOTAL_LEVELS;
         ++level)
    {
        dungeon.LoadLevel(level);

        std::cout << "\nLevel " << level
                  << ": " << dungeon.GetName()
                  << '\n';

        Rectangle arena = dungeon.GetArena();

        Vector2 spawn = dungeon.GetSpawnPosition();

        Rectangle playerBounds{
            spawn.x - 20,
            spawn.y - 32,
            40, 60
        };

        if (!InsideArena(playerBounds, arena) ||
            dungeon.Collides(playerBounds))
        {
            std::cout << "  FAIL: Player spawn\n";
            ++failures;
        }
        else
        {
            std::cout << "  PASS: Player spawn\n";
        }

        auto enemies = SpawnData::Enemies(level);
        auto items = SpawnData::Items(level);

        int validEnemies = 0;
        int validItems = 0;

        for (const auto& enemy : enemies)
        {
            Rectangle bounds{
                enemy.position.x - 15,
                enemy.position.y - 15,
                30, 30
            };

            if (!InsideArena(bounds, arena) ||
                dungeon.Collides(bounds))
            {
                std::cout
                    << "  FAIL: Enemy at "
                    << enemy.position.x << ", "
                    << enemy.position.y << '\n';

                ++failures;
            }
            else
            {
                ++validEnemies;
            }
        }

        std::vector<Rectangle> itemBounds;

        for (const auto& spawnItem : items)
        {
            Item item(
                spawnItem.type,
                spawnItem.position,
                spawnItem.value
            );

            Rectangle bounds = item.GetBounds();

            bool blocked =
                !InsideArena(bounds, arena) ||
                dungeon.Collides(bounds);

            for (Rectangle previous : itemBounds)
            {
                if (CheckCollisionRecs(bounds, previous))
                    blocked = true;
            }

            if (blocked)
            {
                std::cout
                    << "  FAIL: Item at "
                    << spawnItem.position.x << ", "
                    << spawnItem.position.y << '\n';

                ++failures;
            }
            else
            {
                ++validItems;
                itemBounds.push_back(bounds);
            }
        }

        std::cout
            << "  Valid enemies: "
            << validEnemies << "/"
            << enemies.size() << '\n';

        std::cout
            << "  Valid items: "
            << validItems << "/"
            << items.size() << '\n';

        if (enemies.size() !=
            static_cast<std::size_t>(
                LevelData::Get(level).enemyCount))
        {
            std::cout << "  FAIL: Enemy count mismatch\n";
            ++failures;
        }
    }

    std::cout << "\n============================\n";

    if (failures == 0)
    {
        std::cout << "ALL LEVEL VALIDATIONS PASSED\n";
    }
    else
    {
        std::cout << failures
                  << " VALIDATION FAILURES\n";
    }

    return failures == 0 ? 0 : 1;
}
