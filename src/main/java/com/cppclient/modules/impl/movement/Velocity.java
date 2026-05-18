package com.cppclient.modules.impl.movement;

import com.cppclient.CppNative;
import com.cppclient.modules.Module;
import com.cppclient.modules.settings.*;
import org.lwjgl.glfw.GLFW;

public class Velocity extends Module {
    private final SliderSetting horizontal = slider("Horizontal", "Horizontal knockback %", 0.0, 0.0, 100.0);
    private final SliderSetting vertical = slider("Vertical", "Vertical knockback %", 0.0, 0.0, 100.0);
    private final ModeSetting mode = mode("Mode", "Velocity mode", "Cancel", "Cancel", "Reduce", "Push");
    private final BooleanSetting onlyHurt = bool("OnlyHurt", "Only when taking damage", true);

    public Velocity() {
        super("Velocity", "Reduces knockback", GLFW.GLFW_KEY_V, Category.MOVEMENT);
    }

    @Override
    public void onTick() {
        if (!isPlayerValid()) return;

        var vel = mc.player.getVelocity();
        float[] result = CppNative.solveVelocity(
            (float)vel.x, (float)vel.y, (float)vel.z,
            horizontal.getFloat(), vertical.getFloat(),
            mode.getValue(), onlyHurt.getValue(), mc.player.hurtTime);

        if (result != null && result.length >= 4 && result[3] > 0.5f) {
            mc.player.setVelocity(result[0], result[1], result[2]);
        }
    }
}
