#pragma once

#include "Enemy.h"
#include "Item.h"
#include "Config.h"

#include <vector>

struct EnemySpawn
{
    EnemyType type;
    Vector2 position;
};

struct ItemSpawn
{
    ItemType type;
    Vector2 position;
    int value;
};

namespace SpawnData
{
    inline std::vector<EnemySpawn> Enemies(int level)
    {
        using E = EnemyType;

        switch (level)
        {
            case 1:
                return {
                    {E::SLIME, {190, 350}},
                    {E::SLIME, {1090, 350}},
                    {E::SKELETON, {640, 220}}
                };

            case 2:
                return {
                    {E::SLIME, {190, 300}},
                    {E::SKELETON, {410, 480}},
                    {E::SKELETON, {640, 240}},
                    {E::WRAITH, {1100, 300}}
                };

            case 3:
                return {
                    {E::SLIME, {180, 320}},
                    {E::SKELETON, {380, 330}},
                    {E::SKELETON, {640, 240}},
                    {E::SKELETON, {880, 350}},
                    {E::WRAITH, {1100, 350}}
                };

            case 4:
                return {
                    {E::SLIME, {180, 200}},
                    {E::SLIME, {380, 420}},
                    {E::SKELETON, {640, 240}},
                    {E::SKELETON, {820, 400}},
                    {E::WRAITH, {1080, 200}},
                    {E::WRAITH, {1100, 550}}
                };

            case 5:
                return {
                    {E::SLIME, {180, 220}},
                    {E::SKELETON, {350, 350}},
                    {E::SKELETON, {930, 350}},
                    {E::SKELETON, {1100, 220}},
                    {E::WRAITH, {640, 230}},
                    {E::WRAITH, {580, 420}},
                    {E::WRAITH, {700, 420}}
                };

            case 6:
                return {
                    {E::SKELETON, {150, 280}},
                    {E::SKELETON, {340, 470}},
                    {E::SKELETON, {540, 250}},
                    {E::WRAITH, {540, 470}},
                    {E::WRAITH, {740, 350}},
                    {E::WRAITH, {940, 240}},
                    {E::WRAITH, {940, 490}},
                    {E::WRAITH, {1140, 350}}
                };

            case 7:
                return {
                    {E::SKELETON, {180, 320}},
                    {E::SKELETON, {460, 220}},
                    {E::SKELETON, {820, 220}},
                    {E::SKELETON, {1100, 320}},
                    {E::SKELETON, {640, 350}},
                    {E::WRAITH, {460, 380}},
                    {E::WRAITH, {820, 380}},
                    {E::WRAITH, {640, 200}},
                    {E::WRAITH, {180, 550}},
                    {E::WRAITH, {1100, 550}}
                };

            case 8:
                return {
                    {E::SKELETON, {380, 350}},
                    {E::SKELETON, {900, 350}},
                    {E::WRAITH, {200, 200}},
                    {E::WRAITH, {1080, 200}}
                };

            default:
                return {};
        }
    }

    inline std::vector<ItemSpawn> Items(int level)
    {
        using I = ItemType;

        constexpr int H = Config::POTION_HEAL_AMOUNT;
        constexpr int C = Config::COIN_PICKUP_VALUE;
        constexpr int T = Config::CHEST_COIN_REWARD;

        switch (level)
        {
            case 1:
                return {
                    {I::HEALTH_POTION, {180, 420}, H},
                    {I::HEALTH_POTION, {1100, 420}, H},
                    {I::COIN, {350, 350}, C},
                    {I::COIN, {930, 350}, C},
                    {I::COIN, {640, 350}, C},
                    {I::TREASURE_CHEST, {640, 210}, T}
                };

            case 2:
                return {
                    {I::HEALTH_POTION, {400, 380}, H},
                    {I::HEALTH_POTION, {850, 530}, H},
                    {I::COIN, {190, 260}, C},
                    {I::COIN, {400, 550}, C},
                    {I::COIN, {640, 350}, C},
                    {I::COIN, {1100, 400}, C},
                    {I::TREASURE_CHEST, {1140, 230}, T}
                };

            case 3:
                return {
                    {I::HEALTH_POTION, {180, 400}, H},
                    {I::HEALTH_POTION, {1100, 400}, H},
                    {I::COIN, {380, 400}, C},
                    {I::COIN, {640, 350}, C},
                    {I::COIN, {880, 420}, C},
                    {I::COIN, {640, 470}, C},
                    {I::TREASURE_CHEST, {640, 200}, 30}
                };

            case 4:
                return {
                    {I::HEALTH_POTION, {180, 470}, H},
                    {I::HEALTH_POTION, {640, 430}, H},
                    {I::HEALTH_POTION, {1100, 380}, H},
                    {I::COIN, {180, 300}, C},
                    {I::COIN, {380, 350}, C},
                    {I::COIN, {640, 320}, C},
                    {I::COIN, {850, 500}, C},
                    {I::COIN, {1100, 230}, C},
                    {I::TREASURE_CHEST, {640, 200}, 35}
                };

            case 5:
                return {
                    {I::HEALTH_POTION, {180, 420}, H},
                    {I::HEALTH_POTION, {640, 420}, H},
                    {I::HEALTH_POTION, {1100, 420}, H},
                    {I::COIN, {180, 300}, C},
                    {I::COIN, {350, 380}, C},
                    {I::COIN, {640, 300}, C},
                    {I::COIN, {930, 380}, C},
                    {I::COIN, {1100, 300}, C},
                    {I::TREASURE_CHEST, {640, 200}, 40}
                };

            case 6:
                return {
                    {I::HEALTH_POTION, {150, 370}, H},
                    {I::HEALTH_POTION, {540, 350}, H},
                    {I::HEALTH_POTION, {940, 350}, H},
                    {I::COIN, {340, 350}, C},
                    {I::COIN, {340, 540}, C},
                    {I::COIN, {540, 220}, C},
                    {I::COIN, {740, 450}, C},
                    {I::COIN, {940, 220}, C},
                    {I::COIN, {1140, 420}, C},
                    {I::TREASURE_CHEST, {1140, 230}, 45}
                };

            case 7:
                return {
                    {I::HEALTH_POTION, {180, 400}, H},
                    {I::HEALTH_POTION, {1100, 440}, H},
                    {I::HEALTH_POTION, {460, 540}, H},
                    {I::HEALTH_POTION, {820, 540}, H},
                    {I::COIN, {250, 350}, C},
                    {I::COIN, {460, 320}, C},
                    {I::COIN, {640, 300}, C},
                    {I::COIN, {820, 320}, C},
                    {I::COIN, {1030, 350}, C},
                    {I::COIN, {640, 450}, C},
                    {I::TREASURE_CHEST, {640, 240}, 50}
                };

            case 8:
                return {
                    {I::HEALTH_POTION, {180, 380}, H},
                    {I::HEALTH_POTION, {1100, 380}, H},
                    {I::HEALTH_POTION, {640, 470}, H},
                    {I::COIN, {380, 420}, 10},
                    {I::COIN, {900, 420}, 10},
                    {I::TREASURE_CHEST, {640, 220}, 75}
                };

            default:
                return {};
        }
    }
}
