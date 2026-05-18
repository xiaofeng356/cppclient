#pragma once

namespace hv {

struct TotemAction {
    int action;       // 0 = none, 1 = swap, 2 = switchSlot
    int totemSlot;    // inventory slot with totem
    int targetSlot;   // hotbar slot to switch to
};

class AutoTotemSolver {
public:
    TotemAction solve(bool hasTotemOffhand, const int* items, int invSize,
                      int currentSlot, bool preferSlot, bool autoSwitch);
};

} // namespace hv
