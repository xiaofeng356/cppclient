package com.cppclient;

import net.fabricmc.loader.api.FabricLoader;
import java.io.*;
import java.nio.file.*;

public final class CppNative {
    private static boolean loaded = false;

    private CppNative() {}

    public static void load() {
        if (loaded) return;
        try {
            String libName = System.mapLibraryName("cppclient_native");
            Path tmpDir = Files.createTempDirectory("cppclient_native_");
            Path libPath = tmpDir.resolve(libName);

            String resourcePath = "/native/" + libName;
            try (InputStream is = CppNative.class.getResourceAsStream(resourcePath)) {
                if (is == null) {
                    String nativePath = System.getProperty("cppclient.native.path");
                    if (nativePath != null && Files.exists(Path.of(nativePath))) {
                        System.load(nativePath);
                    } else {
                        CppClientMod.LOGGER.warn("Native library not found in JAR: {}, trying system", resourcePath);
                        System.loadLibrary("cppclient_native");
                    }
                    loaded = true;
                    return;
                }
                Files.copy(is, libPath, StandardCopyOption.REPLACE_EXISTING);
            }
            libPath.toFile().deleteOnExit();
            tmpDir.toFile().deleteOnExit();
            System.load(libPath.toAbsolutePath().toString());
            loaded = true;
            CppClientMod.LOGGER.info("Native library loaded: {}", libPath);
        } catch (Exception e) {
            throw new RuntimeException("Failed to load native library", e);
        }
    }

    public static native void init();
    public static native void shutdown();
    public static native void onClientTick(float partialTicks);
    public static native void onWorldRender(float[] projMatrix, float[] modelMatrix, int w, int h);

    // Aimbot
    public static native float[] calculateAimAngles(
        double localX, double localY, double localZ,
        double targetX, double targetY, double targetZ,
        float currentYaw, float currentPitch,
        float aimSpeed, float aimFov);

    // Killaura
    public static native boolean shouldAttack(
        double localX, double localY, double localZ,
        double targetX, double targetY, double targetZ,
        float targetYaw, float targetPitch,
        double range, float fov);

    public static native int selectTarget(
        double[] positions, Object[] targetData, int mode, int sort);

    public static native float[] calculateKillauraAngles(
        double localX, double localY, double localZ,
        double targetX, double targetY, double targetZ,
        float currentYaw, float currentPitch, float speed);

    // AutoTotem
    public static native int[] solveAutoTotem(
        boolean hasTotemOffhand, int[] inventoryItems,
        int currentSlot, boolean preferSlot, boolean autoSwitch);

    // Velocity
    public static native float[] solveVelocity(
        float velX, float velY, float velZ,
        float horizontal, float vertical,
        String mode, boolean onlyHurt, int hurtTime);

    // Flight
    public static native double[] solveFlight(
        String mode, float speed,
        double posX, double posY, double posZ,
        boolean jumping, boolean sneaking,
        boolean glide, boolean antiKick, int packetCounter);

    // ESP
    public static native float[] worldToScreen(
        double x, double y, double z,
        float[] projMatrix, float[] modelMatrix,
        int w, int h);

    public static native float[] getESPBox(
        double x, double y, double z, double height,
        float[] projMatrix, float[] modelMatrix,
        int w, int h, float health, float maxHealth);

    // Optimizer
    public static native float getOptimizedEntityDist(float base, int quality);
    public static native float getParticleMult(int quality);

    // System Optimizations (OS-level)
    public static native String runOptimizations(int flags);

    // System Info
    public static native String getSystemReport();
    public static native String getOsName();

    // Logger
    public static native String initLogger(String basePath);
    public static native boolean logCoordDeath(double x, double y, double z, float yaw, float pitch, String dimension);
    public static native boolean logCoordLogin(double x, double y, double z, float yaw, float pitch, String dimension);
    public static native boolean logCoordTeleport(double x, double y, double z, float yaw, float pitch, String dimension);
    public static native boolean logChatMessage(String message, String sender, boolean isIncoming);
    public static native boolean logChatCommand(String command);

    // Mouse
    public static native float[] smoothMouse(float deltaX, float deltaY, float sensitivity, float smoothness);
}
