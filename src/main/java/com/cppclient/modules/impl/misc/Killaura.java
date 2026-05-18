package com.cppclient.modules.impl.misc;

import com.cppclient.modules.Module;
import com.cppclient.modules.settings.*;
import net.minecraft.entity.Entity;
import net.minecraft.entity.LivingEntity;
import net.minecraft.entity.player.PlayerEntity;
import net.minecraft.util.Hand;
import org.lwjgl.glfw.GLFW;

import java.util.ArrayList;
import java.util.List;

public class Killaura extends Module {
    private final SliderSetting range = slider("Range", "Attack range", 4.5, 1.0, 8.0);
    private final SliderSetting fov = slider("FOV", "Field of view", 180.0, 5.0, 360.0);
    private final SliderSetting cps = slider("CPS", "Attacks per second", 10.0, 1.0, 20.0);
    private final ModeSetting mode = mode("Mode", "Attack mode", "Single", "Single", "Switch");
    private final ModeSetting sort = mode("Sort", "Target sorting", "Distance", "Distance", "Health", "HurtTime");
    private final BooleanSetting attackPlayers = bool("Players", "Attack other players", true);
    private final BooleanSetting attackMobs = bool("Mobs", "Attack hostile mobs", false);
    private final BooleanSetting attackPassive = bool("Passive", "Attack passive mobs", false);

    public Killaura() {
        super("Killaura", "Automatically attacks nearby entities", GLFW.GLFW_KEY_R, Category.MISC);
    }

    @Override
    public void onTick() {
        if (!isPlayerValid() || mc.interactionManager == null) return;

        float cooldown = mc.player.getAttackCooldownProgress(0.5f);
        int requiredTicks = Math.max(1, (int)(20.0f / cps.getFloat()));
        boolean ready = cooldown >= 0.9f;

        if (mode.getValue().equals("Single") && ready) {
            Entity target = findBestTarget();
            if (target != null) {
                attack(target);
            }
        } else if (mode.getValue().equals("Switch")) {
            Entity target = findBestTarget();
            if (target != null && ready) {
                attack(target);
            }
        }
    }

    private Entity findBestTarget() {
        if (mc.world == null || mc.player == null) return null;
        double maxRange = range.getDouble();
        float fovAngle = (float)fov.getDouble();

        Entity best = null;
        double bestScore = Double.MAX_VALUE;
        String sortMode = sort.getValue();

        for (Entity e : mc.world.getEntities()) {
            if (e == mc.player || !e.isAlive() || e.isRemoved()) continue;
            if (!(e instanceof LivingEntity)) continue;
            if (mc.player.distanceTo(e) > maxRange) continue;
            if (!isInFOV(e, fovAngle)) continue;
            if (e instanceof PlayerEntity && !attackPlayers.getValue()) continue;

            double score;
            switch (sortMode) {
                case "Health":
                    score = ((LivingEntity)e).getHealth();
                    break;
                case "HurtTime":
                    score = -((LivingEntity)e).hurtTime;
                    break;
                default:
                    score = mc.player.distanceTo(e);
            }

            if (score < bestScore) {
                bestScore = score;
                best = e;
            }
        }

        return best;
    }

    private boolean isInFOV(Entity target, float fov) {
        var vec = target.getPos().subtract(mc.player.getPos()).normalize();
        var look = mc.player.getRotationVec(1.0f).normalize();
        double dot = Math.max(-1.0, Math.min(1.0, vec.dotProduct(look)));
        double angle = Math.acos(dot);
        return Math.toDegrees(angle) <= fov;
    }

    private void attack(Entity target) {
        mc.interactionManager.attackEntity(mc.player, target);
        mc.player.swingHand(Hand.MAIN_HAND);
    }
}
