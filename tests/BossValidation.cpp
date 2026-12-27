#include "BossRules.h"
#include <iostream>

namespace
{
    int failures = 0;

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
    using namespace BossRules;

    Check(MAX_HEALTH == 600,
        "Balanced boss maximum health");

    Check(GetPhase(600) == Phase::AWAKENING,
        "Initial boss phase");

    Check(GetPhase(401) == Phase::AWAKENING,
        "First phase boundary");

    Check(GetPhase(400) == Phase::WRATH,
        "Second phase transition");

    Check(GetPhase(201) == Phase::WRATH,
        "Second phase boundary");

    Check(GetPhase(200) == Phase::FINAL_STAND,
        "Final phase transition");

    Check(GetPhase(1) == Phase::FINAL_STAND,
        "Boss remains alive at one HP");

    Check(GetPhase(0) == Phase::DEFEATED,
        "Boss defeated at zero HP");

    Check(ApplyDamage(600, 35) == 565,
        "Upgraded sword damage");

    Check(ApplyDamage(10, 35) == 0,
        "Health cannot become negative");

    Check(ApplyDamage(600, -20) == 600,
        "Negative damage rejected");

    auto first = GetStats(Phase::AWAKENING);
    auto second = GetStats(Phase::WRATH);
    auto final = GetStats(Phase::FINAL_STAND);

    Check(first.damage == 18 &&
          second.damage == 24 &&
          final.damage == 30,
        "Balanced attack damage");

    Check(first.speed < second.speed &&
          second.speed < final.speed,
        "Increasing movement speed");

    Check(first.attackRadius < second.attackRadius &&
          second.attackRadius < final.attackRadius,
        "Increasing attack radius");

    Check(first.recovery > second.recovery &&
          second.recovery > final.recovery,
        "Decreasing recovery periods");

    Check(first.windup >= 1.10f &&
          second.windup >= 0.95f &&
          final.windup >= 0.80f,
        "Fair attack warning durations");

    Check(GOLD_REWARD == 300,
        "Final boss gold reward");

    std::cout << "\n============================\n";

    if (failures == 0)
        std::cout << "ALL BOSS VALIDATIONS PASSED\n";
    else
        std::cout << failures << " VALIDATION FAILURES\n";

    return failures == 0 ? 0 : 1;
}
