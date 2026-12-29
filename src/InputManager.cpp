#include "InputManager.h"
#include "InputMath.h"
#include "DisplayManager.h"
#include "FontManager.h"
#include "Theme.h"

#include <algorithm>
#include <cmath>

namespace
{
#if defined(PLATFORM_ANDROID) || defined(PLATFORM_IOS)
    bool touchEnabled = true;
#else
    bool touchEnabled = false;
#endif

    constexpr Vector2 JOYSTICK{135, 540};
    constexpr Vector2 ATTACK{1140, 540};
    constexpr Vector2 INTERACT{1000, 590};

    constexpr Rectangle PAUSE{
        1090, 100, 145, 48
    };

    constexpr float JOYSTICK_RADIUS = 90;
    constexpr float ATTACK_RADIUS = 65;
    constexpr float INTERACT_RADIUS = 48;

    Vector2 touchMovement{};

    bool attackDown = false;
    bool interactDown = false;
    bool pauseDown = false;

    bool attackPressed = false;
    bool interactPressed = false;
    bool pausePressed = false;

    int joystickId = -1;

    Vector2 JoystickMovement(Vector2 point)
    {
        return InputMath::JoystickMovement(
            point,
            JOYSTICK,
            JOYSTICK_RADIUS,
            12.0f
        );
    }

    void DrawAction(
        Vector2 center,
        float radius,
        const char* label,
        bool pressed)
    {
        DrawCircleV(
            center,
            radius,
            Fade(
                pressed
                    ? Theme::ACCENT_GOLD
                    : Theme::BACKGROUND,
                0.78f
            )
        );

        DrawRing(
            center,
            radius - 3,
            radius,
            0, 360, 48,
            Fade(Theme::GOLD_LIGHT, 0.85f)
        );

        FontManager::DrawCentered(
            label,
            center.x,
            center.y - 11,
            19,
            pressed
                ? WHITE
                : Theme::GOLD_LIGHT
        );
    }
}

namespace InputManager
{
    void SetTouchControls(bool enabled)
    {
        touchEnabled = enabled;

        touchMovement = Vector2{0, 0};
        joystickId = -1;

        attackDown = false;
        interactDown = false;
        pauseDown = false;

        attackPressed = false;
        interactPressed = false;
        pausePressed = false;
    }

    bool TouchControlsEnabled()
    {
        return touchEnabled;
    }

    void Update()
    {
        if (IsKeyPressed(KEY_F2))
        {
            SetTouchControls(!touchEnabled);
        }

        attackPressed = false;
        interactPressed = false;
        pausePressed = false;

        touchMovement = Vector2{0, 0};

        if (!touchEnabled)
            return;

        bool nextAttack = false;
        bool nextInteract = false;
        bool nextPause = false;

        bool joystickFound = false;

        int touchCount = GetTouchPointCount();

        auto processPoint = [&](Vector2 point, int id)
        {
            if (id == joystickId ||
                (joystickId == -1 &&
                 CheckCollisionPointCircle(
                     point,
                     JOYSTICK,
                     JOYSTICK_RADIUS)))
            {
                joystickId = id;
                joystickFound = true;

                touchMovement =
                    JoystickMovement(point);

                return;
            }

            if (CheckCollisionPointCircle(
                point, ATTACK, ATTACK_RADIUS))
            {
                nextAttack = true;
            }

            if (CheckCollisionPointCircle(
                point, INTERACT, INTERACT_RADIUS))
            {
                nextInteract = true;
            }

            if (CheckCollisionPointRec(
                point, PAUSE))
            {
                nextPause = true;
            }
        };

        if (touchCount > 0)
        {
            for (int i = 0; i < touchCount; ++i)
            {
                processPoint(
                    DisplayManager::ScreenToGame(
                        GetTouchPosition(i)
                    ),
                    GetTouchPointId(i)
                );
            }
        }
        else if (
            IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            processPoint(
                GetMousePosition(),
                -2
            );
        }

        if (!joystickFound)
            joystickId = -1;

        attackPressed =
            nextAttack && !attackDown;

        interactPressed =
            nextInteract && !interactDown;

        pausePressed =
            nextPause && !pauseDown;

        attackDown = nextAttack;
        interactDown = nextInteract;
        pauseDown = nextPause;
    }

    Vector2 Movement()
    {
        Vector2 movement = touchMovement;

        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
            movement.y -= 1.0f;

        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
            movement.y += 1.0f;

        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
            movement.x -= 1.0f;

        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
            movement.x += 1.0f;

        return InputMath::Normalize(movement);
    }

    bool AttackPressed()
    {
        return IsKeyPressed(KEY_SPACE) ||
            attackPressed;
    }

    bool InteractPressed()
    {
        return IsKeyPressed(KEY_E) ||
            interactPressed;
    }

    bool PausePressed()
    {
        return IsKeyPressed(KEY_ESCAPE) ||
            pausePressed;
    }

    void DrawTouchControls()
    {
        if (!touchEnabled)
            return;

        DrawCircleV(
            JOYSTICK,
            JOYSTICK_RADIUS,
            Fade(Theme::BACKGROUND, 0.72f)
        );

        DrawRing(
            JOYSTICK,
            JOYSTICK_RADIUS - 3,
            JOYSTICK_RADIUS,
            0, 360, 48,
            Fade(Theme::GOLD_LIGHT, 0.8f)
        );

        DrawRing(
            JOYSTICK,
            59, 61,
            0, 360, 48,
            Fade(Theme::GOLD_DARK, 0.7f)
        );

        Vector2 knob{
            JOYSTICK.x + touchMovement.x * 54,
            JOYSTICK.y + touchMovement.y * 54
        };

        DrawCircleV(
            knob,
            29,
            Fade(Theme::ACCENT_GOLD, 0.85f)
        );

        DrawRing(
            knob,
            26, 29,
            0, 360, 32,
            Theme::GOLD_LIGHT
        );

        DrawAction(
            ATTACK,
            ATTACK_RADIUS,
            "ATTACK",
            attackDown
        );

        DrawAction(
            INTERACT,
            INTERACT_RADIUS,
            "INTERACT",
            interactDown
        );

        DrawRectangleRounded(
            PAUSE, 0.2f, 6,
            Fade(Theme::BACKGROUND, 0.85f)
        );

        DrawRectangleLinesEx(
            PAUSE, 2,
            Theme::GOLD_DARK
        );

        FontManager::DrawCentered(
            "PAUSE",
            PAUSE.x + PAUSE.width / 2,
            PAUSE.y + 12,
            20,
            Theme::GOLD_LIGHT
        );
    }
}
