#include "FontManager.h"

namespace
{
    Font titleFont{};
    Font bodyFont{};
    Font boldFont{};

    bool titleLoaded = false;
    bool bodyLoaded = false;
    bool boldLoaded = false;

    Font LoadGameFont(
        const char* path,
        int size,
        bool& loaded)
    {
        loaded = false;

        if (!FileExists(path))
        {
            TraceLog(
                LOG_WARNING,
                "Font file not found: %s",
                path
            );

            return GetFontDefault();
        }

        Font font = LoadFontEx(
            path,
            size,
            nullptr,
            0
        );

        if (font.texture.id == 0 ||
            font.texture.id ==
                GetFontDefault().texture.id)
        {
            TraceLog(
                LOG_WARNING,
                "Using default font for: %s",
                path
            );

            return GetFontDefault();
        }

        SetTextureFilter(
            font.texture,
            TEXTURE_FILTER_BILINEAR
        );

        loaded = true;

        return font;
    }
}

namespace FontManager
{
    void Load()
    {
        titleFont = LoadGameFont(
            "assets/fonts/Cinzel.ttf",
            96,
            titleLoaded
        );

        bodyFont = LoadGameFont(
            "assets/fonts/Lato-Regular.ttf",
            64,
            bodyLoaded
        );

        boldFont = LoadGameFont(
            "assets/fonts/Lato-Bold.ttf",
            64,
            boldLoaded
        );
    }

    void Unload()
    {
        if (titleLoaded)
        {
            UnloadFont(titleFont);
        }

        if (bodyLoaded)
        {
            UnloadFont(bodyFont);
        }

        if (boldLoaded)
        {
            UnloadFont(boldFont);
        }

        titleLoaded = false;
        bodyLoaded = false;
        boldLoaded = false;
    }

    Font Title()
    {
        return titleLoaded
            ? titleFont
            : GetFontDefault();
    }

    Font Body()
    {
        return bodyLoaded
            ? bodyFont
            : GetFontDefault();
    }

    Font Bold()
    {
        return boldLoaded
            ? boldFont
            : GetFontDefault();
    }

    void Draw(
        const char* text,
        float x,
        float y,
        float size,
        Color color)
    {
        DrawTextEx(
            Body(),
            text,
            Vector2{x, y},
            size,
            1.0f,
            color
        );
    }

    void DrawCentered(
        const char* text,
        float centerX,
        float y,
        float size,
        Color color,
        bool heading)
    {
        Font font = heading
            ? Title()
            : Body();

        float spacing = heading ? 2.0f : 1.0f;

        Vector2 dimensions = MeasureTextEx(
            font,
            text,
            size,
            spacing
        );

        DrawTextEx(
            font,
            text,
            Vector2{
                centerX - dimensions.x / 2.0f,
                y
            },
            size,
            spacing,
            color
        );
    }

    float Measure(
        const char* text,
        float size)
    {
        return MeasureTextEx(
            Body(),
            text,
            size,
            1.0f
        ).x;
    }
}
