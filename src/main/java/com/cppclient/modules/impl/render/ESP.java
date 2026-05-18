package com.cppclient.modules.impl.render;

import com.cppclient.CppNative;
import com.cppclient.events.EventHandler;
import com.cppclient.modules.Module;
import com.cppclient.modules.settings.*;
import net.minecraft.client.util.math.MatrixStack;
import net.minecraft.entity.Entity;
import net.minecraft.entity.player.PlayerEntity;
import net.minecraft.text.Text;
import org.joml.Matrix4f;
import org.lwjgl.glfw.GLFW;

public class ESP extends Module {
    private final ModeSetting mode = mode("Mode", "ESP rendering mode", "2D Box", "2D Box", "3D Box", "Glow");
    private final BooleanSetting health = bool("Health", "Show health bar", true);
    private final BooleanSetting name = bool("Name", "Show player name", true);
    private final BooleanSetting tracer = bool("Tracer", "Show tracer line", false);
    private final BooleanSetting onlyVisible = bool("OnlyVisible", "Only visible entities", false);
    private final SliderSetting range = slider("Range", "Max render distance", 64.0, 10.0, 256.0);

    public ESP() {
        super("ESP", "See players through walls", GLFW.GLFW_KEY_T, Category.RENDER);
    }

    @Override
    public void onRender(float tickDelta) {
        if (mc.world == null || mc.player == null) return;

        String m = mode.getValue();
        double r = range.getDouble();

        for (Entity entity : mc.world.getEntities()) {
            if (!(entity instanceof PlayerEntity target)) continue;
            if (target == mc.player) continue;
            if (!target.isAlive()) continue;
            if (mc.player.distanceTo(target) > r) continue;

            double x = target.prevX + (target.getX() - target.prevX) * tickDelta;
            double y = target.prevY + (target.getY() - target.prevY) * tickDelta;
            double z = target.prevZ + (target.getZ() - target.prevZ) * tickDelta;

            float[] bottom = CppNative.worldToScreen(x, y, z,
                getProjMatrix(), getModelMatrix(),
                mc.getWindow().getWidth(), mc.getWindow().getHeight());
            float[] top = CppNative.worldToScreen(x, y + target.getHeight(), z,
                getProjMatrix(), getModelMatrix(),
                mc.getWindow().getWidth(), mc.getWindow().getHeight());

            if (bottom == null || top == null) continue;

            float h = target.getHealth();
            int color = h > 16f ? 0xFF00FF00 : h > 8f ? 0xFFFFAA00 : 0xFFFF0000;

            if (m.equals("2D Box")) {
                draw2DBox(bottom[0], top[1], bottom[1], color);
            }
            if (health.getValue()) {
                drawHealthBar(bottom[0], top[1], bottom[1], h, target.getMaxHealth());
            }
            if (name.getValue()) {
                drawName(target, bottom[0], top[1]);
            }
        }
    }

    private void draw2DBox(float centerX, float topY, float bottomY, int color) {
        float halfW = 18;
        int c = color & 0x00FFFFFF | 0x4D000000;
        fillRect(centerX - halfW, topY, centerX + halfW, bottomY, c);
        fillRect(centerX - 2, topY, centerX + 2, bottomY, 0xCC000000);
    }

    private void drawHealthBar(float centerX, float topY, float bottomY, float health, float maxHealth) {
        float barH = bottomY - topY;
        float fill = (health / maxHealth) * barH;
        int color = health > 16f ? 0xFF00FF00 : health > 8f ? 0xFFFFAA00 : 0xFFFF0000;
        fillRect(centerX + 20, topY + barH - fill, centerX + 23, bottomY, color);
        fillRect(centerX + 20, topY, centerX + 23, bottomY, 0x66000000);
    }

    private void drawName(PlayerEntity target, float centerX, float topY) {
        var ctx = EventHandler.currentContext;
        if (ctx == null) return;
        var text = mc.textRenderer;
        String nameStr = target.getName().getString();
        int w = text.getWidth(nameStr);
        int h = text.fontHeight;
        fillRect(centerX - w / 2f - 2, topY - h - 2, centerX + w / 2f + 2, topY, 0x66000000);
        ctx.drawText(text, nameStr, (int)(centerX - w / 2f), (int)(topY - h), 0xFFFFFFFF, false);
    }

    private void fillRect(float x1, float y1, float x2, float y2, int color) {
        var ctx = EventHandler.currentContext;
        if (ctx == null) return;
        ctx.fill((int)x1, (int)y1, (int)x2, (int)y2, color);
    }

    private float[] getProjMatrix() {
        var mat = new Matrix4f();
        if (mc.gameRenderer != null)
            mat = mc.gameRenderer.getBasicProjectionMatrix(1f);
        float[] arr = new float[16];
        if (mat != null) mat.get(arr);
        return arr;
    }

    private float[] getModelMatrix() {
        float[] arr = new float[16];
        if (mc.gameRenderer != null) {
            var camera = mc.gameRenderer.getCamera();
            if (camera != null) {
                new Matrix4f().identity()
                    .rotateY((float)Math.toRadians(180 - camera.getYaw()))
                    .rotateX((float)Math.toRadians(-camera.getPitch()))
                    .get(arr);
            }
        }
        return arr;
    }
}
