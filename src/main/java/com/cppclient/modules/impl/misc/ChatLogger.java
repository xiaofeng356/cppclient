package com.cppclient.modules.impl.misc;

import com.cppclient.CppNative;
import com.cppclient.modules.Module;
import com.cppclient.modules.settings.*;
import org.lwjgl.glfw.GLFW;

public class ChatLogger extends Module {
    private final BooleanSetting logIncoming = bool("LogIncoming", "Log incoming chat messages", true);
    private final BooleanSetting logOutgoing = bool("LogOutgoing", "Log your own chat messages", true);
    private final BooleanSetting logCommands = bool("LogCommands", "Log sent commands", true);

    public ChatLogger() {
        super("ChatLogger", "Logs chat messages and commands to file", GLFW.GLFW_KEY_U, Category.MISC);
    }

    public boolean shouldLogIncoming() { return isEnabled() && logIncoming.getValue(); }
    public boolean shouldLogOutgoing() { return isEnabled() && logOutgoing.getValue(); }
    public boolean shouldLogCommands() { return isEnabled() && logCommands.getValue(); }

    @Override
    public void onTick() {
    }
}
