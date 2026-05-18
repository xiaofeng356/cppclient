#pragma once
#include <cstdint>
#include <vector>
#include <cmath>

namespace hv {

struct ScreenPos {
    float x, y;
    bool visible;
};

struct ESPBox {
    float centerX, topY, bottomY;
    float health, maxHealth;
    bool visible;
};

class ESPRenderer {
public:
    ScreenPos worldToScreen(double x, double y, double z,
                            const float proj[16], const float model[16],
                            int w, int h);

    ESPBox getBoxData(double x, double y, double z, double height,
                      const float proj[16], const float model[16],
                      int w, int h, float health, float maxHealth);
};

} // namespace hv
