package com.cppclient.events;

import com.cppclient.CppClient;
import com.cppclient.CppNative;
import com.cppclient.CppClientMod;
import com.cppclient.gui.clickgui.ClickGUI;
import com.cppclient.modules.Module;
import com.cppclient.modules.impl.misc.ChatLogger;
import com.cppclient.modules.impl.misc.CoordLogger;
import net.fabricmc.fabric.api.client.event.lifecycle.v1.ClientTickEvents;
import net.fabricmc.fabric.api.client.message.v1.ClientReceiveMessageEvents;
import net.fabricmc.fabric.api.client.message.v1.ClientSendMessageEvents;
import net.fabricmc.fabric.api.client.rendering.v1.HudRenderCallback;
import net.minecraft.client.MinecraftClient;
import net.minecraft.client.gui.DrawContext;
import net.minecraft.client.render.RenderTickCounter;
import net.minecraft.entity.Entity;
import net.minecraft.entity.player.PlayerEntity;
import net.minecraft.network.message.MessageType;
import net.minecraft.network.message.SignedMessage;
import org.lwjgl.glfw.GLFW;
import java.time.Instant;
import com.mojang.authlib.GameProfile;
import net.minecraft.text.Text;

public class EventHandler {
    private final MinecraftClient mc = MinecraftClient.getInstance();
    private final KeybindHandler keybindHandler = new KeybindHandler();

    public void register() {
        ClientTickEvents.END_CLIENT_TICK.register(this::onKeyTick);
        ClientTickEvents.START_CLIENT_TICK.register(this::onClientTick);
        HudRenderCallback.EVENT.register(this::onHudRender);

        ClientReceiveMessageEvents.CHAT.register(this::onReceiveChat);
        ClientReceiveMessageEvents.GAME.register(this::onReceiveGame);
        ClientSendMessageEvents.COMMAND.register(this::onSendCommand);
        ClientSendMessageEvents.CHAT.register(this::onSendChat);
    }

    private void onReceiveChat(Text message, SignedMessage signedMessage, GameProfile sender, MessageType.Parameters params, Instant timestamp) {
        ChatLogger cl = CppClient.INSTANCE.moduleManager.get(ChatLogger.class);
        if (cl != null && cl.shouldLogIncoming()) {
            CppNative.logChatMessage(message.getString(), sender.getName(), true);
        }
    }

    private void onReceiveGame(Text message, boolean overlay) {
        ChatLogger cl = CppClient.INSTANCE.moduleManager.get(ChatLogger.class);
        if (cl != null && cl.shouldLogIncoming()) {
            CppNative.logChatMessage(message.getString(), "", true);
        }
    }

    private void onSendCommand(String command) {
        ChatLogger cl = CppClient.INSTANCE.moduleManager.get(ChatLogger.class);
        if (cl != null && cl.shouldLogCommands()) {
            CppNative.logChatCommand(command);
        }
    }

    private void onSendChat(String message) {
        ChatLogger cl = CppClient.INSTANCE.moduleManager.get(ChatLogger.class);
        if (cl != null && cl.shouldLogOutgoing()) {
            CppNative.logChatMessage(message, mc.player != null ? mc.player.getName().getString() : "", false);
        }
    }

    private void onKeyTick(MinecraftClient mc) {
        if (mc.currentScreen != null) return;
        var handle = mc.getWindow().getHandle();
        if (handle == 0) return;

        if (GLFW.glfwGetKey(handle, GLFW.GLFW_KEY_RIGHT_SHIFT) == GLFW.GLFW_PRESS) {
            mc.setScreen(ClickGUI.getInstance());
        }

        keybindHandler.checkBinds(handle);
    }

    public static DrawContext currentContext = null;

    private void onHudRender(DrawContext context, RenderTickCounter tickCounter) {
        currentContext = context;
        if (mc.player == null || mc.world == null) return;
        try {
            CppClient.INSTANCE.moduleManager.onRender(tickCounter.getTickDelta(true));
        } catch (Exception ignored) {}
    }

    private void onClientTick(MinecraftClient mc) {
        if (mc.player == null || mc.world == null) return;
        try {
            CppClient.INSTANCE.moduleManager.onTick();
        } catch (Exception ignored) {}
    }

    public static PlayerEntity getClosestPlayer(double range, float fov) {
        MinecraftClient mc = MinecraftClient.getInstance();
        if (mc.player == null || mc.world == null) return null;

        PlayerEntity closest = null;
        double closestDist = range * range;

        for (Entity entity : mc.world.getEntities()) {
            if (!(entity instanceof PlayerEntity target)) continue;
            if (target == mc.player || !target.isAlive()) continue;

            double distSq = mc.player.squaredDistanceTo(target);
            if (distSq > range * range) continue;

            if (distSq < closestDist && isInFOV(mc.player, target, fov)) {
                closestDist = distSq;
                closest = target;
            }
        }
        return closest;
    }

    private static boolean isInFOV(PlayerEntity player, Entity target, float fov) {
        try {
            var vec = target.getPos().subtract(player.getPos()).normalize();
            var look = player.getRotationVec(1.0f).normalize();
            double dot = Math.max(-1.0, Math.min(1.0, vec.dotProduct(look)));
            return Math.toDegrees(Math.acos(dot)) <= fov;
        } catch (Exception e) {
            return true;
        }
    }
}
