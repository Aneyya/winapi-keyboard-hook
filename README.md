# Windows Low-Level Keyboard Hook (`WH_KEYBOARD_LL`)

**Disclaimer:** This project was created strictly for educational and local testing purposes to demonstrate Windows API low-level hooks, Win32 message loops, and keyboard layout translation. Running input monitoring software without explicit authorization from the system owner is illegal and violates privacy laws.

Polska wersja dokumentacji znajduje się w pliku [README_PL.md](README_PL.md).

## Overview

A lightweight C++ demonstration of how Windows processes low-level keyboard events using native WinAPI (`SetWindowsHookExW` with `WH_KEYBOARD_LL`). The application runs transparently in a visible console window, logs active window titles alongside translated keystrokes in UTF-8, and releases system hooks cleanly upon receiving `Ctrl+C`.

## Key WinAPI Mechanisms Used

- **Low-Level Hook Registration (`SetWindowsHookExW` / `UnhookWindowsHookEx`):** Installs a global `WH_KEYBOARD_LL` callback (`KeyboardProc`) on a dedicated worker thread (`CreateThread`).
- **Win32 Message Loop (`GetMessageW` / `TranslateMessage` / `DispatchMessageW`):** Drives event delivery for the low-level hook and terminates gracefully upon receiving `WM_QUIT`.
- **Keyboard Layout & Unicode Translation (`ToUnicodeEx` / `MapVirtualKeyW`):** Translates virtual-key codes (`vkCode`) into UTF-8 characters respecting the active keyboard layout and modifier state (`GetKeyboardState`).
- **Active Window Context (`GetForegroundWindow` / `GetWindowTextA`):** Captures the title of the currently focused window for each input event.
- **Graceful Shutdown (`SetConsoleCtrlHandler` / `PostThreadMessageW`):** Intercepts `CTRL_C_EVENT` / `CTRL_CLOSE_EVENT` to post `WM_QUIT` to the hook thread, ensuring `UnhookWindowsHookEx` and file streams close cleanly.

## Project Structure

    winapi-keyboard-hook/
    ├── keyboard_hook.h     # Function declarations and WinAPI callback signatures
    ├── keyboard_hook.cpp   # WH_KEYBOARD_LL hook logic, key translation, and UTF-8 logging
    ├── main.cpp            # Entry point, worker thread lifecycle, and Ctrl+C handler
    ├── README.md           
    └── README_PL.md        

## Build & Run

### Option 1: Visual Studio (MSVC)
1. Open the solution/project in Visual Studio (`x64` Debug or Release).
2. Build (`Ctrl+Shift+B`) and run (`Ctrl+F5`).
3. Press `Ctrl+C` in the console window to unhook and exit cleanly.

### Option 2: MinGW-w64 (`g++`)

    g++ -std=c++17 -O2 main.cpp keyboard_hook.cpp -o winapi-keyboard-hook.exe -luser32
    ./winapi-keyboard-hook.exe

Events are written locally to `input_events.log` in the working directory (excluded from Git via `.gitignore`).
"""