package com.cppclient.mixin;

import com.cppclient.CppClient;
import com.cppclient.modules.impl.movement.Velocity;
import net.minecraft.client.MinecraftClient;
import net.minecraft.network.packet.s2c.play.EntityVelocityUpdateS2CPacket;
import net.minecraft.network.packet.s2c.play.ExplosionS2CPacket;
import org.spongepowered.asm.mixin.Mixin;
import org.spongepowered.asm.mixin.injection.At;
import org.spongepowered.asm.mixin.injection.Inject;
import org.spongepowered.asm.mixin.injection.callback.CallbackInfo;
import net.minecraft.client.network.ClientPlayNetworkHandler;

@Mixin(ClientPlayNetworkHandler.class)
public class MixinClientConnection {

    @Inject(method = "onEntityVelocityUpdate", at = @At("HEAD"), cancellable = true)
    private void onVelocity(EntityVelocityUpdateS2CPacket packet, CallbackInfo ci) {
        MinecraftClient mc = MinecraftClient.getInstance();
        if (mc.world == null) return;

        Velocity vel = CppClient.INSTANCE.moduleManager.get(Velocity.class);
        if (vel != null && vel.isEnabled() && packet.getEntityId() == mc.player.getId()) {
            if (vel.isEnabled()) {
                ci.cancel();
            }
        }
    }

    @Inject(method = "onExplosion", at = @At("HEAD"), cancellable = true)
    private void onExplosion(ExplosionS2CPacket packet, CallbackInfo ci) {
        MinecraftClient mc = MinecraftClient.getInstance();
        Velocity vel = CppClient.INSTANCE.moduleManager.get(Velocity.class);
        if (vel != null && vel.isEnabled()) {
            ci.cancel();
        }
    }
}
