package com.cppclient.modules;

import com.cppclient.CppNative;
import com.cppclient.modules.settings.*;
import net.minecraft.client.MinecraftClient;
import net.minecraft.client.network.ClientPlayerEntity;
import net.minecraft.text.Text;

import java.util.ArrayList;
import java.util.List;

public abstract class Module {
    public enum Category { RENDER, MOVEMENT, PLAYER, MISC }

    protected final MinecraftClient mc = MinecraftClient.getInstance();
    protected final String name;
    protected final String description;
    protected final int defaultKey;
    protected final Category category;
    protected boolean enabled = false;
    protected final List<Setting<?>> settings = new ArrayList<>();

    public Module(String name, String description, int defaultKey, Category category) {
        this.name = name;
        this.description = description;
        this.defaultKey = defaultKey;
        this.category = category;
    }

    public String getName() { return name; }
    public String getDescription() { return description; }
    public int getDefaultKey() { return defaultKey; }
    public Category getCategory() { return category; }
    public boolean isEnabled() { return enabled; }
    public List<Setting<?>> getSettings() { return settings; }

    public void toggle() {
        if (enabled) onDisable();
        else onEnable();
    }

    public void setEnabled(boolean enabled) {
        if (this.enabled == enabled) return;
        if (enabled) onEnable();
        else onDisable();
    }

    protected void onEnable() {
        this.enabled = true;
        if (mc.player != null) {
            mc.player.sendMessage(Text.literal("§a[+] §f" + name + " §7enabled"), true);
        }
    }

    protected void onDisable() {
        this.enabled = false;
        if (mc.player != null) {
            mc.player.sendMessage(Text.literal("§c[-] §f" + name + " §7disabled"), true);
        }
    }

    public void onTick() {}
    public void onRender(float tickDelta) {}

    public boolean isPlayerValid() {
        return mc.player != null && mc.world != null && mc.player.isAlive();
    }

    protected BooleanSetting bool(String name, String desc, boolean def) {
        BooleanSetting s = new BooleanSetting(name, desc, def);
        settings.add(s);
        return s;
    }

    protected SliderSetting slider(String name, String desc, Number def, Number min, Number max) {
        SliderSetting s = new SliderSetting(name, desc, def, min, max);
        settings.add(s);
        return s;
    }

    protected ModeSetting mode(String name, String desc, String def, String... modes) {
        ModeSetting s = new ModeSetting(name, desc, def, modes);
        settings.add(s);
        return s;
    }
}
