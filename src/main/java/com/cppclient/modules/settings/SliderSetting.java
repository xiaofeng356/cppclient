package com.cppclient.modules.settings;

import java.util.function.Consumer;

public class SliderSetting extends Setting<Number> {
    private final Number min, max;
    private final Class<?> type; // Integer, Float, Double

    public SliderSetting(String name, String description, Number defaultValue, Number min, Number max) {
        super(name, description, defaultValue);
        this.min = min;
        this.max = max;
        this.type = defaultValue.getClass();
    }

    public Number getMin() { return min; }
    public Number getMax() { return max; }

    public int getInt() { return value.intValue(); }
    public float getFloat() { return value.floatValue(); }
    public double getDouble() { return value.doubleValue(); }

    public void set(Number val) {
        if (val.doubleValue() < min.doubleValue()) val = min;
        if (val.doubleValue() > max.doubleValue()) val = max;
        if (type == Integer.class) value = val.intValue();
        else if (type == Float.class) value = val.floatValue();
        else value = val.doubleValue();
    }

    @Override
    public void load(String data) {
        try {
            if (type == Integer.class) value = Integer.parseInt(data);
            else if (type == Float.class) value = Float.parseFloat(data);
            else value = Double.parseDouble(data);
        } catch (NumberFormatException ignored) {}
    }

    @Override
    public String save() { return value.toString(); }
}
