package com.cppclient.modules.impl.player;

import com.cppclient.CppNative;
import com.cppclient.modules.Module;
import com.cppclient.modules.settings.*;
import net.minecraft.item.Items;
import net.minecraft.screen.slot.SlotActionType;
import org.lwjgl.glfw.GLFW;

public class AutoTotem extends Module {
    private final ModeSetting totemHand = mode("TotemHand", "Which hand to place totem in", "Offhand", "Offhand", "MainHand");
    private final BooleanSetting preferSlot = bool("PreferSlot", "Move totem to preferred slot first", true);
    private final BooleanSetting autoSwitch = bool("AutoSwitch", "Auto switch back to previous slot", true);
    private final BooleanSetting notify = bool("Notify", "Show message when totem placed", true);

    public AutoTotem() {
        super("AutoTotem", "Automatically places totems", GLFW.GLFW_KEY_U, Category.PLAYER);
    }

    @Override
    public void onTick() {
        if (!isPlayerValid() || mc.interactionManager == null) return;

        var offhand = mc.player.getOffHandStack();
        if (offhand.getItem() == Items.TOTEM_OF_UNDYING) return;

        var inv = mc.player.getInventory();
        int invSize = inv.size();
        int[] items = new int[invSize];
        for (int i = 0; i < invSize; i++) {
            items[i] = inv.getStack(i).getItem() == Items.TOTEM_OF_UNDYING ? 449 : 0;
        }

        int[] result = CppNative.solveAutoTotem(false, items, inv.selectedSlot,
            preferSlot.getValue(), autoSwitch.getValue());
        if (result == null || result.length < 1) return;
        int action = result[0];
        int totemSlot = result[1];

        if (action == 0) return;

        int currentSlot = inv.selectedSlot;

        if (action == 2 && totemSlot >= 0 && totemSlot < 9) {
            inv.selectedSlot = totemSlot;
        } else if (action == 1 && totemSlot >= 0) {
            mc.interactionManager.clickSlot(mc.player.playerScreenHandler.syncId,
                45, 0, SlotActionType.PICKUP, mc.player);
            mc.interactionManager.clickSlot(mc.player.playerScreenHandler.syncId,
                totemSlot < 9 ? 36 + totemSlot : totemSlot,
                0, SlotActionType.PICKUP, mc.player);
            mc.interactionManager.clickSlot(mc.player.playerScreenHandler.syncId,
                45, 0, SlotActionType.PICKUP, mc.player);

            if (autoSwitch.getValue() && currentSlot != totemSlot && totemSlot < 9) {
                inv.selectedSlot = currentSlot;
            }
        }

        if (notify.getValue()) {
            mc.player.sendMessage(
                net.minecraft.text.Text.literal("§a[Totem] §fPlaced totem"), true);
        }
    }
}
