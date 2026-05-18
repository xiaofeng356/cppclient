# 🖥️ Cpp Client — A Fabric Minecraft Utility Client

[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![Minecraft](https://img.shields.io/badge/Minecraft-1.21.4-brightgreen)](https://minecraft.net)
[![Fabric](https://img.shields.io/badge/Mod%20Loader-Fabric-dbd0b4)](https://fabricmc.net)
[![C++](https://img.shields.io/badge/C%2B%2B-20-00599C)](https://isocpp.org)
[![Java](https://img.shields.io/badge/Java-21-ED8B00)](https://java.com)

**Cpp Client** is a modular Minecraft utility client that combines a **Java GUI** (ClickGUI) with **C++ business logic** via JNI. The C++ backend handles all heavy computation — aim calculations, entity filtering, inventory solving, system optimizations, and file I/O — while Java handles rendering and Minecraft API interaction.

> ⚠️ **Educational Purpose Only.** This project is designed for learning about game modding, JNI integration, and C++/Java interop. Use at your own risk on servers that permit utility mods.

---

## ✨ Features

| Module | Description | C++ Logic |
|--------|-------------|-----------|
| **🎯 KillAura** | Auto-attacks entities with configurable range/FOV/cooldown | Target selection & attack decision |
| **🎯 Aimbot** | Smooth aim assist with configurable speed & FOV | Angle calculation & smoothing |
| **👁️ ESP** | 2D box ESP with health bar & color coding | World-to-screen projection |
| **🛡️ AutoTotem** | Auto-equips totem in offhand | Inventory scan & slot selection |
| **💨 Velocity** | Reduces/removes knockback | Velocity vector modification |
| **🪽 Flight** | Creative/NCP/Cubecraft flight modes | Motion vector calculation |
| **📝 CoordLogger** | Logs coords on death, login, teleport | File I/O via C++ |
| **💬 ChatLogger** | Logs chat messages & commands | File I/O via C++ |

### ⚙️ System Features
- **OS-Level Optimizations** — Process priority, CPU affinity, I/O priority, GPU threaded optimization, TCP fast-open
- **System Report** — Detailed hardware/software report at startup
- **Safety Wrappers** — Signal handlers (SIGSEGV/SIGFPE/SIGABRT), NaN clamping, path traversal prevention

---

## 📁 Project Structure

```
CppClient/
├── src/main/java/com/cppclient/     # Java source
│   ├── CppClient.java               # Main client class
│   ├── CppClientMod.java            # Fabric mod entrypoint
│   ├── CppNative.java               # JNI native method declarations
│   ├── events/                      # Fabric event handlers
│   ├── gui/clickgui/                # ClickGUI (Java Screen)
│   ├── mixins/                      # Fabric mixins
│   └── modules/                     # Module system
│       ├── impl/misc/               # Aimbot, KillAura, CoordLogger, ChatLogger
│       ├── impl/movement/           # Flight, Velocity
│       ├── impl/player/             # AutoTotem
│       └── impl/render/             # ESP
├── native/src/                      # C++ source
│   ├── main/                        # JNI bridge, file_util
│   ├── modules/                     # aimbot, esp, killaura, autototem, velocity, flight, coordlogger, chatlogger
│   ├── utils/                       # math_utils, game_utils
│   ├── optimizations/               # OS-specific optimizers (Linux/Windows)
│   ├── info/                        # System info (OS, CPU, GPU, RAM, Kernel, Java)
│   └── safe/                        # Safety wrappers (JNI, math, file, memory, signal)
└── build.gradle                     # Gradle build (Java 21, Fabric Loom 1.16)
```

---

## 🚀 Getting Started

### Prerequisites
- **Java 21** (JDK)
- **CMake ≥ 3.20**
- **C++20 compiler** (GCC, Clang, or MSVC)
- **Git**

### Build & Run

```bash
# Clone the repository
git clone https://github.com/yourusername/CppClient.git
cd CppClient

# Build native library + Java + run
./gradlew runClient
```

The build process:
1. CMake configures and builds the C++ shared library (`libcppclient_native.so`)
2. Gradle compiles Java sources
3. Fabric Loom launches Minecraft with the mod

### Development Mode

```bash
# Build only
./gradlew build

# Run with Gradle (auto-includes native lib path)
./gradlew runClient
```

---

## 🧠 Architecture

```
┌─────────────────────────────────────────────────┐
│                   Minecraft                      │
│  ┌─────────────────────────────────────────────┐│
│  │         Java (Fabric Mod)                   ││
│  │  ┌──────────┐  ┌──────────┐  ┌──────────┐  ││
│  │  │ ClickGUI │  │ Module   │  │ Event    │  ││
│  │  │ (Screen) │  │ Manager  │  │ Handler  │  ││
│  │  └──────────┘  └────┬─────┘  └──────────┘  ││
│  │                     │                       ││
│  │  ┌──────────────────▼──────────────────┐   ││
│  │  │         CppNative (JNI)             │   ││
│  │  └──────────────────┬──────────────────┘   ││
│  └─────────────────────┼───────────────────────┘│
└────────────────────────┼────────────────────────┘
                         │ JNI
┌────────────────────────▼────────────────────────┐
│              C++ Native Library                   │
│  ┌──────────┐ ┌──────────┐ ┌──────────────────┐ │
│  │ Modules  │ │ Utils    │ │ Optimizations    │ │
│  │ (Aimbot, │ │ (Math,   │ │ (CPU, GPU, I/O,  │ │
│  │  KillAura│ │  Game)   │ │  Memory, TCP)    │ │
│  │  ...)    │ │          │ │                   │ │
│  └──────────┘ └──────────┘ └──────────────────┘ │
│  ┌──────────┐ ┌──────────┐ ┌──────────────────┐ │
│  │ Info     │ │ Safe     │ │ Signal Handlers  │ │
│  │ (System  │ │ (JNI     │ │ (SIGSEGV,        │ │
│  │  Report) │ │  Guards) │ │  SIGFPE, SIGABRT)│ │
│  └──────────┘ └──────────┘ └──────────────────┘ │
└──────────────────────────────────────────────────┘
```

### Key Design Decisions
- **C++ does decisions, Java applies API** — C++ modules compute results (target, velocity, slot), Java calls Minecraft APIs
- **No C++ rendering** — ClickGUI is a Java Screen for stability
- **Crash-safe C++** — All syscalls are best-effort, signal handlers prevent JVM crashes
- **All file I/O in C++** — Logger, file operations stay in native code

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| `Right Shift` | Open/Close ClickGUI |
| `R` | KillAura toggle |
| `C` | Aimbot toggle |
| `X` | ESP toggle |
| `V` | Velocity toggle |
| `G` | Flight toggle |
| `Z` | AutoTotem toggle |
| `Y` | CoordLogger toggle |
| `U` | ChatLogger toggle |

> Keybinds can be remapped in the ClickGUI settings.

---

## 🛠️ Configuration

Module settings are accessible via the ClickGUI:
- **Left-click** a module to toggle it on/off
- **Right-click** a module to open its per-module settings panel

Settings persist through the session but are not yet saved to disk.

---

## 📋 Requirements

- **OS**: Linux (primary), Windows, macOS (experimental)
- **Java**: 21+
- **RAM**: 4 GB allocated (`-Xmx4G`)
- **GPU**: OpenGL 3.2+ capable

---

## 📄 License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.

---

## 🙏 Acknowledgments

- [FabricMC](https://fabricmc.net/) — Mod loader
- [Fabric Loom](https://github.com/FabricMC/fabric-loom) — Gradle plugin
- [LWJGL](https://www.lwjgl.org/) — OpenGL bindings
- [CMake](https://cmake.org/) — Build system
