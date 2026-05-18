#include "autototem.hpp"

namespace hv {

// Item IDs: 449 = TOTEM_OF_UNDYING (1.21.4 registry)
static constexpr int TOTEM_ID = 449;

TotemAction AutoTotemSolver::solve(bool hasTotemOffhand, const int* items, int invSize,
                                    int currentSlot, bool preferSlot, bool autoSwitch) {
    TotemAction result{0, -1, -1};

    // Already holding totem
    if (hasTotemOffhand) return result;

    // Find totem in inventory
    for (int i = 0; i < invSize; i++) {
        if (items[i] == TOTEM_ID) {
            result.totemSlot = i;
            break;
        }
    }

    if (result.totemSlot < 0) return result; // no totem found

    // Decide: swap or switch
    if (preferSlot && currentSlot != result.totemSlot && result.totemSlot < 9) {
        result.action = 2; // switch hotbar slot
        result.targetSlot = result.totemSlot;
    } else {
        result.action = 1; // swap via click
    }

    return result;
}

} // namespace hv
