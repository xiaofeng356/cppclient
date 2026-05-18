package com.cppclient.modules;

import com.cppclient.modules.impl.misc.Aimbot;
import com.cppclient.modules.impl.misc.Killaura;
import com.cppclient.modules.impl.render.ESP;
import com.cppclient.modules.impl.movement.Flight;
import com.cppclient.modules.impl.movement.Velocity;
import com.cppclient.modules.impl.player.AutoTotem;
import com.cppclient.modules.impl.misc.CoordLogger;
import com.cppclient.modules.impl.misc.ChatLogger;
import java.util.*;
import java.util.stream.Collectors;

public class ModuleManager {
    private final List<Module> modules = new ArrayList<>();
    private final Map<Class<? extends Module>, Module> moduleMap = new HashMap<>();

    public void registerAll() {
        register(new Killaura());
        register(new Aimbot());
        register(new ESP());
        register(new Velocity());
        register(new Flight());
        register(new AutoTotem());
        register(new CoordLogger());
        register(new ChatLogger());
    }

    private void register(Module module) {
        modules.add(module);
        moduleMap.put(module.getClass(), module);
    }

    @SuppressWarnings("unchecked")
    public <T extends Module> T get(Class<T> clazz) {
        return (T) moduleMap.get(clazz);
    }

    public List<Module> getModules() {
        return Collections.unmodifiableList(modules);
    }

    public List<Module> getEnabledModules() {
        return modules.stream().filter(Module::isEnabled).collect(Collectors.toList());
    }

    public void onTick() {
        for (Module module : modules) {
            if (module.isEnabled()) module.onTick();
        }
    }

    public void onRender(float tickDelta) {
        for (Module module : modules) {
            if (module.isEnabled()) module.onRender(tickDelta);
        }
    }

    public Module getByName(String name) {
        return modules.stream()
            .filter(m -> m.getName().equalsIgnoreCase(name))
            .findFirst().orElse(null);
    }
}
