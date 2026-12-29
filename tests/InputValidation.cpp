#include "InputMath.h"

#include <cmath>
#include <iostream>

namespace
{
    int failures = 0;

    bool Near(float a, float b)
    {
        return std::abs(a - b) < 0.001f;
    }

    void Check(bool condition, const char* name)
    {
        std::cout
            << (condition ? "PASS: " : "FAIL: ")
            << name << '\n';

        if (!condition)
            ++failures;
    }
}

int main()
{
    auto original = InputMath::FitViewport(
        1280, 720, 1280, 720
    );

    Check(
        Near(original.width, 1280) &&
        Near(original.height, 720) &&
        Near(original.x, 0) &&
        Near(original.y, 0),
        "Original resolution preserved"
    );

    auto hd = InputMath::FitViewport(
        1920, 1080, 1280, 720
    );

    Check(
        Near(hd.width, 1920) &&
        Near(hd.height, 1080),
        "Full HD scaling"
    );

    auto phone = InputMath::FitViewport(
        2340, 1080, 1280, 720
    );

    Check(
        Near(phone.width, 1920) &&
        Near(phone.height, 1080) &&
        Near(phone.x, 210),
        "Landscape phone aspect ratio"
    );

    auto tablet = InputMath::FitViewport(
        1024, 768, 1280, 720
    );

    Check(
        Near(tablet.width, 1024) &&
        Near(tablet.height, 576) &&
        Near(tablet.y, 96),
        "Tablet letterboxing"
    );

    auto small = InputMath::FitViewport(
        800, 450, 1280, 720
    );

    Check(
        Near(small.width, 800) &&
        Near(small.height, 450),
        "Small window scaling"
    );

    Vector2 center = InputMath::ScreenToGame(
        Vector2{1170, 540},
        phone,
        1.5f
    );

    Check(
        Near(center.x, 640) &&
        Near(center.y, 360),
        "Scaled touchscreen center"
    );

    Vector2 touch = InputMath::ScreenToGame(
        Vector2{412.5f, 810},
        phone,
        1.5f
    );

    Check(
        Near(touch.x, 135) &&
        Near(touch.y, 540),
        "Scaled joystick coordinates"
    );

    Vector2 outside = InputMath::ScreenToGame(
        Vector2{100, 540},
        phone,
        1.5f
    );

    Check(
        outside.x < 0,
        "Letterbox input remains outside game"
    );

    Vector2 diagonal = InputMath::Normalize(
        Vector2{1, 1}
    );

    Check(
        Near(InputMath::Length(diagonal), 1),
        "Diagonal movement normalized"
    );

    Vector2 origin{135, 540};

    auto idle = InputMath::JoystickMovement(
        origin, origin, 90, 12
    );

    Check(
        Near(idle.x, 0) &&
        Near(idle.y, 0),
        "Joystick neutral position"
    );

    auto deadZone = InputMath::JoystickMovement(
        Vector2{140, 545},
        origin, 90, 12
    );

    Check(
        Near(deadZone.x, 0) &&
        Near(deadZone.y, 0),
        "Joystick dead zone"
    );

    auto half = InputMath::JoystickMovement(
        Vector2{186, 540},
        origin, 90, 12
    );

    Check(
        Near(half.x, 0.5f) &&
        Near(half.y, 0),
        "Analog movement magnitude"
    );

    auto right = InputMath::JoystickMovement(
        Vector2{225, 540},
        origin, 90, 12
    );

    Check(
        Near(right.x, 1) &&
        Near(right.y, 0),
        "Full right movement"
    );

    auto up = InputMath::JoystickMovement(
        Vector2{135, 450},
        origin, 90, 12
    );

    Check(
        Near(up.x, 0) &&
        Near(up.y, -1),
        "Full upward movement"
    );

    auto beyond = InputMath::JoystickMovement(
        Vector2{500, 800},
        origin, 90, 12
    );

    Check(
        Near(InputMath::Length(beyond), 1),
        "Joystick movement capped"
    );

    auto invalid = InputMath::JoystickMovement(
        Vector2{500, 800},
        origin, 10, 12
    );

    Check(
        Near(invalid.x, 0) &&
        Near(invalid.y, 0),
        "Invalid joystick configuration handled"
    );

    std::cout << "\n============================\n";

    if (failures == 0)
        std::cout << "ALL INPUT VALIDATIONS PASSED\n";
    else
        std::cout << failures
                  << " VALIDATION FAILURES\n";

    return failures == 0 ? 0 : 1;
}
