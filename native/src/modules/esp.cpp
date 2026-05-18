#include "esp.hpp"
#include <cstring>
#include <algorithm>

namespace hv {

ScreenPos ESPRenderer::worldToScreen(double x, double y, double z,
                                     const float proj[16], const float model[16],
                                     int w, int h) {
    // Transform world → clip space
    double vec[4] = {
        model[0] * x + model[4] * y + model[8]  * z + model[12],
        model[1] * x + model[5] * y + model[9]  * z + model[13],
        model[2] * x + model[6] * y + model[10] * z + model[14],
        model[3] * x + model[7] * y + model[11] * z + model[15]
    };

    double clip[4] = {
        proj[0] * vec[0] + proj[4] * vec[1] + proj[8]  * vec[2] + proj[12] * vec[3],
        proj[1] * vec[0] + proj[5] * vec[1] + proj[9]  * vec[2] + proj[13] * vec[3],
        proj[2] * vec[0] + proj[6] * vec[1] + proj[10] * vec[2] + proj[14] * vec[3],
        proj[3] * vec[0] + proj[7] * vec[1] + proj[11] * vec[2] + proj[15] * vec[3]
    };

    if (clip[3] < 0.001) return {0, 0, false};

    double ndx = clip[0] / clip[3];
    double ndy = clip[1] / clip[3];

    ScreenPos sp;
    sp.x = (float)((ndx + 1.0) * 0.5 * w);
    sp.y = (float)((1.0 - ndy) * 0.5 * h);
    sp.visible = (clip[3] > 0.001) &&
                 (ndx > -1.1f && ndx < 1.1f) &&
                 (ndy > -1.1f && ndy < 1.1f);
    return sp;
}

ESPBox ESPRenderer::getBoxData(double x, double y, double z, double height,
                               const float proj[16], const float model[16],
                               int w, int h, float health, float maxHealth) {
    ESPBox box{};
    auto bottom = worldToScreen(x, y, z, proj, model, w, h);
    auto top = worldToScreen(x, y + height, z, proj, model, w, h);
    box.centerX = bottom.x;
    box.topY = top.y;
    box.bottomY = bottom.y;
    box.health = health;
    box.maxHealth = maxHealth;
    box.visible = bottom.visible && top.visible;
    return box;
}

} // namespace hv
