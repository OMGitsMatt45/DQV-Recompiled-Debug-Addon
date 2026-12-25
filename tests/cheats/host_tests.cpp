#include "Cheats.hpp"

#include <limits>

namespace {
constexpr pc::CheatSettings defaults{};
static_assert(!defaults.battleInvincible && !defaults.noRandomEncounters);
static_assert(defaults.expMultiplier == 1 && defaults.goldMultiplier == 1);

constexpr bool multiplierTable()
{
    constexpr int expected[] = {1, 2, 4, 8, 16, 32, 64};
    constexpr int count = sizeof(expected) / sizeof(expected[0]);
    if (pc::cheatMultiplierCount != count) {
        return false;
    }
    for (int i = 0; i < count; ++i) {
        const int current = expected[i];
        const int previous = expected[i == 0 ? 0 : i - 1];
        const int next = expected[i == count - 1 ? i : i + 1];
        if (pc::cheatMultipliers[i] != current ||
            pc::normalizeCheatMultiplier(current) != current ||
            pc::normalizeCheatMultiplier(current - 1) != previous ||
            pc::changeCheatMultiplier(current, -1) != previous ||
            pc::changeCheatMultiplier(current, 0) != current ||
            pc::changeCheatMultiplier(current, 1) != next) {
            return false;
        }
    }
    return true;
}

static_assert(multiplierTable());
static_assert(pc::normalizeCheatMultiplier(std::numeric_limits<int>::min()) == 1);
static_assert(pc::normalizeCheatMultiplier(std::numeric_limits<int>::max()) == 64);
static_assert(pc::changeCheatMultiplier(7, 0) == 4);
static_assert(pc::changeCheatMultiplier(7, -100) == 2);
static_assert(pc::changeCheatMultiplier(7, 100) == 8);

constexpr int goldCap = 999999;
constexpr int expCap = 0xffffff;
static_assert(pc::scaleCheatReward(2, 4, goldCap) == 8);
static_assert(pc::scaleCheatReward(2, 64, expCap) == 128);
static_assert(pc::scaleCheatReward(5, 7, goldCap) == 20);
static_assert(pc::scaleCheatReward(0, 64, expCap) == 0);
static_assert(pc::scaleCheatReward(-1, 2, goldCap) == 0);
static_assert(pc::scaleCheatReward(-1, 1, goldCap) == -1);
static_assert(pc::scaleCheatReward(goldCap + 1, 1, goldCap) == goldCap + 1);
static_assert(pc::scaleCheatReward(goldCap / 2, 2, goldCap) == goldCap - 1);
static_assert(pc::scaleCheatReward(goldCap / 2 + 1, 2, goldCap) == goldCap);
static_assert(pc::scaleCheatReward(std::numeric_limits<int>::max(), 64, expCap) == expCap);
static_assert(pc::scaleCheatReward(std::numeric_limits<int>::min(), 64, expCap) == 0);
}

int main() {}
