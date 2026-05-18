package com.cppclient.events;

import com.cppclient.CppClient;
import com.cppclient.modules.Module;
import net.minecraft.client.MinecraftClient;
import org.lwjgl.glfw.GLFW;

import java.util.HashMap;
import java.util.Map;

public class KeybindHandler {
    private final Map<Integer, Module> keybinds = new HashMap<>();
    private final boolean[] keyStates = new boolean[GLFW.GLFW_KEY_LAST + 1];

    public KeybindHandler() {
        for (Module module : CppClient.INSTANCE.moduleManager.getModules()) {
            keybinds.put(module.getDefaultKey(), module);
        }
    }

    public void checkBinds(long handle) {
        for (Map.Entry<Integer, Module> entry : keybinds.entrySet()) {
            int key = entry.getKey();
            Module module = entry.getValue();
            boolean pressed = GLFW.glfwGetKey(handle, key) == GLFW.GLFW_PRESS;

            if (pressed && !keyStates[key]) {
                keyStates[key] = true;
                module.toggle();
            } else if (!pressed) {
                keyStates[key] = false;
            }
        }
    }
}
