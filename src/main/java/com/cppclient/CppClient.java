package com.cppclient;

import com.cppclient.events.EventHandler;
import com.cppclient.modules.ModuleManager;

public class CppClient {
    public static final CppClient INSTANCE = new CppClient();

    public ModuleManager moduleManager;
    public EventHandler eventHandler;

    public void init() {
        this.moduleManager = new ModuleManager();
        this.moduleManager.registerAll();

        this.eventHandler = new EventHandler();

        try {
            CppNative.init();
            String osName = CppNative.getOsName();
            CppClientMod.LOGGER.info("Detected OS: {}", osName);
        } catch (Throwable t) {
            CppClientMod.LOGGER.warn("Native init: {}", t.getMessage());
        }

        try {
            String optResult = CppNative.runOptimizations(255);
            CppClientMod.LOGGER.info("System optimizations: {}", optResult);
        } catch (Throwable t) {
            CppClientMod.LOGGER.warn("Optimizations skipped: {}", t != null ? t.getMessage() : "null");
        }

        try {
            String sysReport = CppNative.getSystemReport();
            CppClientMod.LOGGER.info("System Report:\n{}", sysReport);
        } catch (Throwable t) {
            CppClientMod.LOGGER.warn("System report: {}", t.getMessage());
        }

        try {
            String mcDir = net.minecraft.client.MinecraftClient.getInstance().runDirectory.getAbsolutePath();
            String logDir = CppNative.initLogger(mcDir);
            CppClientMod.LOGGER.info("Logger directory: {}", logDir);
        } catch (Throwable t) {
            CppClientMod.LOGGER.warn("Logger init: {}", t.getMessage());
        }

        this.eventHandler.register();

        CppClientMod.LOGGER.info("Cpp Client initialized with {} modules", moduleManager.getModules().size());
    }
}
