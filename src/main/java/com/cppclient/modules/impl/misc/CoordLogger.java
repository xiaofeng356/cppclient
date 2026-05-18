package com.cppclient.modules.impl.misc;

import com.cppclient.CppNative;
import com.cppclient.modules.Module;
import com.cppclient.modules.settings.*;
import org.lwjgl.glfw.GLFW;

public class CoordLogger extends Module {
    private final BooleanSetting logDeath = bool("LogDeath", "Log coords on death", true);
    private final BooleanSetting logLogin = bool("LogLogin", "Log coords on world join", true);
    private final BooleanSetting logTP = bool("LogTP", "Log coords on teleport", true);

    private boolean joined = false;

    public CoordLogger() {
        super("CoordLogger", "Logs coordinates on death/login/teleport", GLFW.GLFW_KEY_Y, Category.MISC);
    }

    @Override
    protected void onEnable() {
        super.onEnable();
        joined = false;
    }

    @Override
    protected void onDisable() {
        super.onDisable();
        joined = false;
    }

    @Override
    public void onTick() {
        if (!isPlayerValid()) return;
        var player = mc.player;
        String dim = mc.world.getRegistryKey().getValue().toString();

        if (!joined) {
            if (logLogin.getValue()) {
                CppNative.logCoordLogin(player.getX(), player.getY(), player.getZ(),
                    player.getYaw(), player.getPitch(), dim);
            }
            joined = true;
        }

        if (logDeath.getValue() && player.hurtTime > 0 && player.getHealth() <= 0.0f) {
            CppNative.logCoordDeath(player.getX(), player.getY(), player.getZ(),
                player.getYaw(), player.getPitch(), dim);
        }

        if (logTP.getValue()) {
            CppNative.logCoordTeleport(player.getX(), player.getY(), player.getZ(),
                player.getYaw(), player.getPitch(), dim);
        }
    }
}
