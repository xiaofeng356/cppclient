package com.cppclient.modules.settings;

public class BooleanSetting extends Setting<Boolean> {
    public BooleanSetting(String name, String description, boolean defaultValue) {
        super(name, description, defaultValue);
    }

    public void toggle() { value = !value; }

    @Override
    public void load(String data) { value = Boolean.parseBoolean(data); }

    @Override
    public String save() { return value.toString(); }
}
