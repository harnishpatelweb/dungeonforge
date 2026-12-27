#include "MenuBackground.h"
#include "Config.h"
#include "Theme.h"
#include "raylib.h"

#include <cmath>
#include <cstdint>

namespace
{
    constexpr int W = Config::SCREEN_WIDTH;
    constexpr int H = Config::SCREEN_HEIGHT;

    float Noise(int x, int y)
    {
        std::uint32_t n =
            static_cast<std::uint32_t>(x) * 374761393u +
            static_cast<std::uint32_t>(y) * 668265263u;

        n = (n ^ (n >> 13)) * 1274126177u;

        return static_cast<float>(n & 1023u) / 1023.0f;
    }

    void DrawStone(Rectangle bounds, int seed)
    {
        int shade = 29 +
            static_cast<int>(Noise(seed, 7) * 17);

        Color stone = {
            static_cast<unsigned char>(shade),
            static_cast<unsigned char>(shade + 1),
            static_cast<unsigned char>(shade + 5),
            255
        };

        DrawRectangleRec(bounds, stone);

        DrawRectangleGradientV(
            static_cast<int>(bounds.x),
            static_cast<int>(bounds.y),
            static_cast<int>(bounds.width),
            static_cast<int>(bounds.height),
            Fade(WHITE, 0.055f),
            Fade(BLACK, 0.28f)
        );

        DrawRectangleLinesEx(
            bounds, 2.0f, Fade(BLACK, 0.65f)
        );

        DrawLineEx(
            Vector2{bounds.x + 3, bounds.y + 3},
            Vector2{
                bounds.x + bounds.width - 3,
                bounds.y + 3
            },
            1.5f,
            Fade(WHITE, 0.09f)
        );

        for (int i = 0; i < 28; ++i)
        {
            float x = bounds.x + 4 +
                Noise(seed, i * 2) *
                (bounds.width - 8);

            float y = bounds.y + 4 +
                Noise(seed, i * 2 + 1) *
                (bounds.height - 8);

            DrawCircleV(
                Vector2{x, y},
                0.6f + Noise(seed, i + 90) * 1.5f,
                Fade(BLACK, 0.18f)
            );
        }

        if (Noise(seed, 200) > 0.72f)
        {
            float x = bounds.x + bounds.width * 0.35f;
            float y = bounds.y + 5;

            DrawLineEx(
                Vector2{x, y},
                Vector2{x + 8, y + 14},
                1.0f,
                Fade(BLACK, 0.5f)
            );

            DrawLineEx(
                Vector2{x + 8, y + 14},
                Vector2{x + 3, y + 27},
                1.0f,
                Fade(BLACK, 0.5f)
            );
        }
    }

    void DrawWalls()
    {
        for (int row = 0; row < 12; ++row)
        {
            int offset = (row % 2) * 60;

            for (int col = -1; col < 12; ++col)
            {
                DrawStone(
                    Rectangle{
                        static_cast<float>(col * 120 + offset),
                        static_cast<float>(row * 64),
                        117.0f,
                        61.0f
                    },
                    row * 31 + col
                );
            }
        }
    }

    void DrawArchway()
    {
        Vector2 center{W / 2.0f, 300.0f};

        DrawCircleV(
            center, 274,
            Color{15, 15, 19, 255}
        );

        DrawRectangle(
            366, 300, 548, 420,
            Color{15, 15, 19, 255}
        );

        for (int i = 0; i < 18; ++i)
        {
            float start = 180.0f + i * 10.0f;
            float end = start + 9.4f;

            int shade = 42 +
                static_cast<int>(Noise(i, 20) * 18);

            Color stone{
                static_cast<unsigned char>(shade),
                static_cast<unsigned char>(shade),
                static_cast<unsigned char>(shade + 5),
                255
            };

            DrawRing(
                center,
                222, 270,
                start, end,
                12,
                stone
            );

            DrawRing(
                center,
                265, 269,
                start, end,
                12,
                Fade(WHITE, 0.10f)
            );
        }

        for (int y = 300; y < H; y += 64)
        {
            DrawStone(
                Rectangle{370, static_cast<float>(y), 48, 61},
                y
            );

            DrawStone(
                Rectangle{862, static_cast<float>(y), 48, 61},
                y + 5
            );
        }

        DrawCircleV(
            center, 219,
            Color{5, 6, 10, 255}
        );

        DrawRectangle(
            421, 300, 438, 420,
            Color{5, 6, 10, 255}
        );

        DrawRing(
            center,
            219, 222,
            180, 360,
            64,
            Fade(Theme::ACCENT_GOLD, 0.15f)
        );
    }

    void DrawPillar(float x)
    {
        DrawRectangle(
            static_cast<int>(x - 15),
            0, 130, H,
            Fade(BLACK, 0.55f)
        );

        for (int y = 0; y < H; y += 72)
        {
            DrawStone(
                Rectangle{
                    x,
                    static_cast<float>(y),
                    105,
                    69
                },
                y + static_cast<int>(x)
            );
        }

        DrawRectangleGradientH(
            static_cast<int>(x),
            0, 105, H,
            Fade(BLACK, 0.45f),
            Fade(WHITE, 0.025f)
        );

        DrawStone(
            Rectangle{x - 12, 35, 129, 35},
            static_cast<int>(x)
        );

        DrawStone(
            Rectangle{x - 15, 610, 135, 45},
            static_cast<int>(x) + 10
        );
    }

    void DrawBanner(float x)
    {
        DrawRectangle(
            static_cast<int>(x - 5),
            100, 100, 8,
            Color{100, 76, 42, 255}
        );

        DrawRectangleGradientH(
            static_cast<int>(x),
            110, 90, 210,
            Color{55, 13, 18, 255},
            Color{92, 26, 29, 255}
        );

        DrawTriangle(
            Vector2{x, 320},
            Vector2{x + 45, 365},
            Vector2{x + 90, 320},
            Color{65, 17, 21, 255}
        );

        DrawRectangleLinesEx(
            Rectangle{x + 5, 115, 80, 200},
            1.0f,
            Fade(Theme::ACCENT_GOLD, 0.45f)
        );

        Vector2 emblem{x + 45, 210};

        DrawPolyLinesEx(
            emblem,
            4, 25, 0, 2,
            Fade(Theme::ACCENT_GOLD, 0.7f)
        );

        DrawLineEx(
            Vector2{emblem.x, emblem.y - 40},
            Vector2{emblem.x, emblem.y + 40},
            3,
            Fade(Theme::ACCENT_GOLD, 0.7f)
        );
    }

    void DrawTorch(float x, float y, float time)
    {
        float flicker =
            0.90f +
            std::sin(time * 9.0f + x) * 0.07f +
            std::sin(time * 17.0f) * 0.04f;

        DrawCircleGradient(
            Vector2{x, y},
            240.0f * flicker,
            Fade(Color{255, 102, 25, 255}, 0.26f),
            BLANK
        );

        DrawCircleGradient(
            Vector2{x, y},
            110.0f * flicker,
            Fade(Color{255, 180, 65, 255}, 0.35f),
            BLANK
        );

        DrawRectangle(
            static_cast<int>(x - 7),
            static_cast<int>(y + 15),
            14, 65,
            Color{35, 28, 25, 255}
        );

        DrawEllipse(
            static_cast<int>(x),
            static_cast<int>(y + 14),
            22, 9,
            Color{70, 48, 30, 255}
        );

        for (int i = 0; i < 9; ++i)
        {
            float sway =
                std::sin(time * 6.0f + i) * 7.0f;

            float height =
                (45.0f + i * 3.0f) * flicker;

            Color flame = i < 4
                ? Color{215, 65, 12, 255}
                : Color{255, 160, 35, 255};

            DrawEllipse(
                static_cast<int>(x + sway),
                static_cast<int>(y - height * 0.35f),
                13.0f - i * 0.7f,
                height * 0.45f,
                Fade(flame, 0.65f)
            );
        }

        DrawEllipse(
            static_cast<int>(x),
            static_cast<int>(y - 5),
            7, 19,
            Color{255, 230, 150, 255}
        );

        for (int i = -2; i <= 2; ++i)
        {
            DrawLineEx(
                Vector2{x + i * 8.0f, y + 2},
                Vector2{x + i * 5.0f, y + 22},
                3.0f,
                Color{39, 30, 25, 255}
            );
        }

        DrawEllipseLines(
            static_cast<int>(x),
            static_cast<int>(y + 2),
            22, 8,
            Color{120, 79, 36, 255}
        );
    }

    void DrawFloor()
    {
        DrawRectangleGradientV(
            0, 540, W, 180,
            Color{22, 23, 28, 255},
            Color{9, 10, 14, 255}
        );

        for (int i = -8; i <= 8; ++i)
        {
            DrawLineEx(
                Vector2{640.0f + i * 25.0f, 540},
                Vector2{640.0f + i * 150.0f, 720},
                1.5f,
                Fade(BLACK, 0.65f)
            );
        }

        for (int i = 0; i < 7; ++i)
        {
            float y = 540 + i * i * 5.0f;

            DrawLineEx(
                Vector2{0, y},
                Vector2{static_cast<float>(W), y},
                1.5f,
                Fade(BLACK, 0.5f)
            );
        }
    }

    void DrawFog(float time)
    {
        for (int i = 0; i < 12; ++i)
        {
            float x = std::fmod(
                i * 173.0f + time * 7.0f,
                W + 300.0f
            ) - 150.0f;

            float y = 600.0f +
                std::sin(time * 0.4f + i) * 28.0f;

            DrawCircleGradient(
                Vector2{x, y},
                130.0f,
                Fade(Color{115, 120, 135, 255}, 0.045f),
                BLANK
            );
        }
    }

    void DrawEmbers(float time)
    {
        for (int i = 0; i < 95; ++i)
        {
            float speed = 14.0f + (i % 8) * 4.0f;

            float x = std::fmod(
                i * 137.53f,
                static_cast<float>(W)
            );

            x += std::sin(
                time * 0.8f + i
            ) * 28.0f;

            float y = H - std::fmod(
                i * 83.17f + time * speed,
                static_cast<float>(H)
            );

            float opacity =
                0.30f +
                std::sin(time * 2.0f + i) * 0.25f;

            float radius =
                0.8f + (i % 4) * 0.45f;

            DrawCircleGradient(
                Vector2{x, y},
                radius * 5.0f,
                Fade(Theme::TORCH, opacity * 0.25f),
                BLANK
            );

            DrawCircleV(
                Vector2{x, y},
                radius,
                Fade(Theme::GOLD_LIGHT, opacity)
            );
        }
    }

    void DrawVignette()
    {
        DrawRectangleGradientH(
            0, 0, 240, H,
            Fade(BLACK, 0.8f), BLANK
        );

        DrawRectangleGradientH(
            W - 240, 0, 240, H,
            BLANK, Fade(BLACK, 0.8f)
        );

        DrawRectangleGradientV(
            0, 0, W, 150,
            Fade(BLACK, 0.7f), BLANK
        );

        DrawRectangleGradientV(
            0, H - 150, W, 150,
            BLANK, Fade(BLACK, 0.75f)
        );
    }
}

namespace MenuBackground
{
    void Draw(float elapsedTime)
    {
        ClearBackground(Theme::BACKGROUND);

        DrawWalls();
        DrawArchway();

        DrawPillar(65);
        DrawPillar(1110);

        DrawBanner(180);
        DrawBanner(1010);

        DrawFloor();

        DrawTorch(320, 290, elapsedTime);
        DrawTorch(960, 290, elapsedTime);

        DrawFog(elapsedTime);
        DrawVignette();
        DrawEmbers(elapsedTime);
    }
}
