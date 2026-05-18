package com.cppclient;

import net.fabricmc.api.ClientModInitializer;
import net.fabricmc.fabric.api.client.event.lifecycle.v1.ClientTickEvents;
import net.fabricmc.fabric.api.client.rendering.v1.WorldRenderEvents;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;

public class CppClientMod implements ClientModInitializer {
    public static final Logger LOGGER = LoggerFactory.getLogger("cppclient");

    @Override
    public void onInitializeClient() {
        LOGGER.info("Initializing Cpp Client v{}", BuildConstants.VERSION);
        CppNative.load();
        CppClient.INSTANCE.init();
    }
}
