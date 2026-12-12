/*
    Educational Project: Windows Low-Level Keyboard Hook Demo (C++ / WinAPI)

    DISCLAIMER: This software was created strictly for educational and local
    testing purposes to demonstrate Windows API message loops and WH_KEYBOARD_LL
    hooks. Running input monitoring tools without explicit authorization from the
    system owner is illegal and violates privacy laws.
*/

#include <iostream>
#include <windows.h>
#include "keyboard_hook.h"

namespace {
    DWORD g_hookThreadId = 0;
}

BOOL WINAPI ConsoleCtrlHandler(DWORD ctrlType) {
    if (ctrlType == CTRL_C_EVENT || ctrlType == CTRL_CLOSE_EVENT || ctrlType == CTRL_BREAK_EVENT) {
        if (g_hookThreadId != 0) {
            PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        }
        return TRUE;
    }
    return FALSE;
}

int main() {
    SetConsoleCtrlHandler(ConsoleCtrlHandler, TRUE);

    HANDLE hThread = CreateThread(NULL, 0, StartHookLoop, NULL, 0, &g_hookThreadId);
    if (hThread == NULL) {
        std::cerr << "[ERROR] Failed to create hook thread.\n";
        return 1;
    }

    std::cout << "[INFO] WinAPI Low-Level Keyboard Hook active.\n";
    std::cout << "[INFO] Events are logged locally to 'input_events.log'.\n";
    std::cout << "[INFO] Press Ctrl+C in this window to unhook and exit cleanly.\n";

    WaitForSingleObject(hThread, INFINITE);
    CloseHandle(hThread);

    std::cout << "[INFO] Hook removed and resources released.\n";
    return 0;
}