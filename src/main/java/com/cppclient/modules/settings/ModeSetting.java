package com.cppclient.modules.settings;

public class ModeSetting extends Setting<String> {
    private final String[] modes;
    private int index;

    public ModeSetting(String name, String description, String defaultValue, String... modes) {
        super(name, description, defaultValue);
        this.modes = modes;
        for (int i = 0; i < modes.length; i++) {
            if (modes[i].equals(defaultValue)) { index = i; break; }
        }
    }

    public String[] getModes() { return modes; }
    public int getIndex() { return index; }

    public void cycle() {
        index = (index + 1) % modes.length;
        value = modes[index];
    }

    public void cycleReverse() {
        index = (index - 1 + modes.length) % modes.length;
        value = modes[index];
    }

    @Override
    public void load(String data) {
        for (int i = 0; i < modes.length; i++) {
            if (modes[i].equals(data)) { index = i; value = modes[i]; return; }
        }
    }

    @Override
    public String save() { return value; }
}
