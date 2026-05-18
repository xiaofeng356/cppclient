package com.cppclient.modules.impl.misc;

import com.cppclient.CppNative;
import com.cppclient.events.EventHandler;
import com.cppclient.modules.Module;
import com.cppclient.modules.settings.*;
import net.minecraft.entity.player.PlayerEntity;
import org.lwjgl.glfw.GLFW;

public class Aimbot extends Module {
    private final SliderSetting range = slider("Range", "Aimbot attack range", 6.0, 1.0, 10.0);
    private final SliderSetting fov = slider("FOV", "Aimbot field of view", 90.0, 5.0, 360.0);
    private final SliderSetting speed = slider("Speed", "Aim smoothing speed", 8.0, 1.0, 20.0);
    private final ModeSetting mode = mode("Mode", "Targeting mode", "Nearest", "Nearest", "FOV", "Health");
    private final ModeSetting sort = mode("Sort", "Target sorting", "Distance", "Distance", "Health", "Angle");

    public Aimbot() {
        super("Aimbot", "Automatically aims at nearby players", GLFW.GLFW_KEY_Y, Category.MISC);
    }

    @Override
    public void onTick() {
        if (!isPlayerValid()) return;

        PlayerEntity target = EventHandler.getClosestPlayer(range.getDouble(), (float)fov.getDouble());
        if (target == null) return;

        float[] angles = CppNative.calculateAimAngles(
            mc.player.getX(), mc.player.getY() + mc.player.getEyeHeight(mc.player.getPose()), mc.player.getZ(),
            target.getX(), target.getY() + target.getEyeHeight(target.getPose()), target.getZ(),
            mc.player.getYaw(), mc.player.getPitch(),
            speed.getFloat(), (float)fov.getDouble()
        );

        if (angles != null && angles.length >= 2) {
            mc.player.setYaw(angles[0]);
            mc.player.setPitch(angles[1]);
        }
    }
}
