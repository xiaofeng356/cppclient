package com.cppclient.modules.impl.movement;

import com.cppclient.CppNative;
import com.cppclient.modules.Module;
import com.cppclient.modules.settings.*;
import net.minecraft.network.packet.c2s.play.PlayerMoveC2SPacket;
import org.lwjgl.glfw.GLFW;

public class Flight extends Module {
    private final SliderSetting speed = slider("Speed", "Flight speed", 0.5, 0.1, 5.0);
    private final ModeSetting mode = mode("Mode", "Flight mode", "Vanilla", "Vanilla", "Motion", "Creative");
    private final BooleanSetting glide = bool("Glide", "Slow fall when not moving", false);
    private final BooleanSetting antiKick = bool("AntiKick", "Prevent flying kick", true);

    private int packetCounter = 0;

    public Flight() {
        super("Flight", "Allows flying", GLFW.GLFW_KEY_G, Category.MOVEMENT);
    }

    @Override
    protected void onEnable() {
        super.onEnable();
        if (mc.player != null) mc.player.getAbilities().flying = false;
    }

    @Override
    protected void onDisable() {
        super.onDisable();
        if (mc.player != null) mc.player.getAbilities().flying = false;
    }

    @Override
    public void onTick() {
        if (!isPlayerValid()) return;

        double[] result = CppNative.solveFlight(
            mode.getValue(), speed.getFloat(),
            mc.player.getX(), mc.player.getY(), mc.player.getZ(),
            mc.options.jumpKey.isPressed(), mc.options.sneakKey.isPressed(),
            glide.getValue(), antiKick.getValue(), packetCounter);

        if (result == null || result.length < 6) return;

        boolean setVelocity = result[3] > 0.5;
        boolean creativeFly = result[4] > 0.5;

        if (creativeFly) {
            mc.player.getAbilities().flying = true;
            mc.player.getAbilities().setFlySpeed((float)result[5]);
            return;
        }

        mc.player.getAbilities().flying = false;

        if (setVelocity) {
            mc.player.setVelocity(result[0], result[1], result[2]);
        }

        if (antiKick.getValue() && packetCounter >= 20) {
            mc.player.networkHandler.sendPacket(
                new PlayerMoveC2SPacket.PositionAndOnGround(
                    mc.player.getX(), mc.player.getY() - 0.03, mc.player.getZ(), true, true));
            packetCounter = 0;
        }

        packetCounter++;
    }
}
