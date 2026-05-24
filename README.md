# Minimal KDE Decoration (Plasma 6)

Minimal is a KDE Plasma 6 window decoration plugin that draws only a simple border frame.
It intentionally removes title bars and window buttons for a cleaner, keyboard-first workflow.

## Features and capabilities

- Minimal frame-only decoration (no title bar, no window buttons)
- Configurable solid border colors for active and inactive states
- Optional gradient borders for active and inactive states
- Configurable border thickness (width)
- Configurable border radius (rounded corners)

## Who this is for

This project is aimed at people coming from tiling window managers like Hyprland or Niri who:

- want to stay on KDE Plasma,
- prefer keyboard navigation and window management,
- do not need title bars or window buttons most of the time.

KDE already ships strong global shortcuts for this style of workflow. Quick examples from KDE docs include:

- `Alt+F4` to close the active window,
- `Ctrl+F10` for Present Windows,
- `Alt+Space` / `Alt+F2` to open KRunner,
- `Meta+Shift+Arrow` to move focus between windows
- `Ctrl+F1..F4` to switch to virtual desktops 1-4.

Shortcut defaults can vary by distro/version, and all of these can be customized in **System Settings > Keyboard > Shortcuts**.

## My example setup

Example bindings for a keyboard-first Plasma setup:

- `Meta+Q` closes windows
- `Meta+Shift+Arrow` moves the focused window to another virtual desktop
- `Meta+F1..F4` navigates virtual desktops
- `Meta+1..9` selects open apps in Task Manager
- `Meta+W` exposes all windows (often `Ctrl+F10` by default)
- `Meta+Return` opens KRunner

## Build (Plasma 6)

### Dependencies

You need a Plasma 6 / KF6 development environment with:

- CMake >= 3.25
- Qt 6 (Core, Gui, Widgets, DBus)
- Extra CMake Modules (ECM)
- KF6: CoreAddons, Config, ConfigWidgets, KCMUtils, I18n
- KDecoration3

On Debian/Ubuntu-based systems, package names are typically similar to:

- `cmake`, `extra-cmake-modules`
- `qt6-base-dev`, `qt6-tools-dev`
- `libkf6coreaddons-dev`, `libkf6config-dev`, `libkf6configwidgets-dev`, `libkf6kcmutils-dev`, `libkf6i18n-dev`
- `libkdecorations3-dev`

## Compile

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
```

## Install

System-wide install:

```bash
sudo cmake --install build
```

For a local user install, set a local prefix during configure:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$HOME/.local"
cmake --build build -j"$(nproc)"
cmake --install build
```

After installation, restart Plasma Shell or log out/in.

## Enable the decoration

1. Open **System Settings**.
2. Go to **Colors & Themes > Window Decorations**.
3. Select **Minimal**.
4. Apply.
