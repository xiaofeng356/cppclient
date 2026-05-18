package com.cppclient.gui.clickgui;

import com.cppclient.CppClient;
import com.cppclient.modules.Module;
import com.cppclient.modules.settings.*;
import net.minecraft.client.gui.DrawContext;
import net.minecraft.client.gui.screen.Screen;
import net.minecraft.text.Text;

import java.util.*;
import java.util.stream.Collectors;

public class ClickGUI extends Screen {
    private static ClickGUI INSTANCE;
    private final List<CategoryPanel> panels = new ArrayList<>();

    public ClickGUI() {
        super(Text.of("ClickGUI"));
        INSTANCE = this;
    }

    public static ClickGUI getInstance() {
        if (INSTANCE == null) INSTANCE = new ClickGUI();
        return INSTANCE;
    }

    @Override
    protected void init() {
        super.init();
        panels.clear();
        int x = 10;
        int pw = Math.min(140, width / 5 - 4);
        for (Module.Category cat : Module.Category.values()) {
            List<Module> mods = CppClient.INSTANCE.moduleManager.getModules().stream()
                .filter(m -> m.getCategory() == cat).collect(Collectors.toList());
            if (mods.isEmpty()) continue;
            panels.add(new CategoryPanel(cat, x, 20, pw, mods));
            x += pw + 4;
        }
    }

    @Override
    public void render(DrawContext context, int mouseX, int mouseY, float delta) {
        renderBackground(context, mouseX, mouseY, delta);
        for (CategoryPanel panel : panels) {
            panel.render(context, mouseX, mouseY);
        }
    }

    @Override
    public boolean mouseClicked(double mouseX, double mouseY, int button) {
        for (CategoryPanel panel : panels) {
            if (panel.mouseClicked(mouseX, mouseY, button)) return true;
        }
        return super.mouseClicked(mouseX, mouseY, button);
    }

    @Override
    public boolean shouldPause() { return false; }

    class CategoryPanel {
        final Module.Category category;
        float x, y;
        final float width;
        final List<Module> modules;
        Module expanded = null;
        boolean dragging;
        float dragOffX, dragOffY;

        CategoryPanel(Module.Category category, float x, float y, float width, List<Module> modules) {
            this.category = category;
            this.x = x;
            this.y = y;
            this.width = width;
            this.modules = modules;
        }

        float getHeight() {
            float h = 22 + modules.size() * 17 + 6;
            if (expanded != null) {
                h += expanded.getSettings().size() * 17 + 4;
            }
            return h;
        }

        void render(DrawContext ctx, int mx, int my) {
            float h = getHeight();
            int ix = (int)x, iy = (int)y, iw = (int)width, ih = (int)h;
            ctx.fill(ix, iy, ix + iw, iy + ih, 0x882A2A3A);
            ctx.fill(ix + 1, iy + 1, ix + iw - 1, iy + ih - 1, 0xCC14141A);

            ctx.drawText(textRenderer, category.name(), ix + 5, iy + 6, 0xFFA0A0D0, false);

            float by = 22;
            for (Module mod : modules) {
                boolean hovered = mx >= ix + 2 && mx <= ix + iw - 2 && my >= iy + by && my <= iy + by + 15;
                int bg = mod.isEnabled() ? (hovered ? 0xAA4A9A4A : 0x883A8A3A) : (hovered ? 0x882A2A3A : 0x661A1A2A);
                ctx.fill(ix + 2, (int)(iy + by), ix + iw - 2, (int)(iy + by + 15), bg);

                boolean sel = mod == expanded;
                int color = mod.isEnabled() ? 0xFFA0FFA0 : sel ? 0xFFFFAA00 : 0xFF909090;
                ctx.drawText(textRenderer, mod.getName(), ix + 5, (int)(iy + by + 3), color, false);
                by += 17;

                if (mod == expanded) {
                    for (Setting<?> setting : mod.getSettings()) {
                        boolean sHovered = mx >= ix + 4 && mx <= ix + iw - 4 && my >= iy + by && my <= iy + by + 15;
                        int sBg = sHovered ? 0x442A2A3A : 0x221A1A2A;
                        ctx.fill(ix + 4, (int)(iy + by), ix + iw - 4, (int)(iy + by + 15), sBg);

                        String name = setting.getName();
                        ctx.drawText(textRenderer, name, ix + 6, (int)(iy + by + 3), 0xFFAAAAAA, false);

                        String val;
                        int valColor;
                        if (setting instanceof BooleanSetting bs) {
                            val = bs.getValue() ? "ON" : "OFF";
                            valColor = bs.getValue() ? 0xFF50FF50 : 0xFFFF5050;
                        } else if (setting instanceof SliderSetting sl) {
                            val = String.format("%.1f", sl.getDouble());
                            valColor = 0xFFA0A0FF;
                        } else if (setting instanceof ModeSetting ms) {
                            val = ms.getValue();
                            valColor = 0xFFA0A0FF;
                        } else {
                            val = "?";
                            valColor = 0xFF909090;
                        }
                        ctx.drawText(textRenderer, val, ix + iw - 4 - textRenderer.getWidth(val), (int)(iy + by + 3), valColor, false);
                        by += 17;
                    }
                    by += 4;
                }
            }
        }

        boolean mouseClicked(double mx, double my, int button) {
            if (mx < x || mx > x + width || my < y || my > y + getHeight()) return false;

            // Header drag
            if (my <= y + 20) {
                dragging = true;
                dragOffX = (float)(mx - x);
                dragOffY = (float)(my - y);
                return true;
            }

            float by = 22;
            for (Module mod : modules) {
                // Check module button click
                if (my >= y + by && my <= y + by + 15) {
                    if (button == 0) {
                        mod.toggle();
                    } else if (button == 1) {
                        expanded = (expanded == mod) ? null : mod;
                    }
                    return true;
                }
                by += 17;

                // Check expanded settings
                if (mod == expanded) {
                    for (Setting<?> setting : mod.getSettings()) {
                        if (my >= y + by && my <= y + by + 15) {
                            if (setting instanceof BooleanSetting bs) {
                                bs.toggle();
                            } else if (setting instanceof ModeSetting ms) {
                                if (button == 0) ms.cycle();
                                else if (button == 1) ms.cycleReverse();
                            }
                            return true;
                        }
                        by += 17;
                    }
                    by += 4;
                }
            }

            return false;
        }
    }
}
