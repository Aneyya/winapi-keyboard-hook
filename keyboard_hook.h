#pragma once
#include <string>
#include <windows.h>

std::string GetTimeStamp();
std::string GetActiveWindowTitle();
std::string VirtualKeyToString(DWORD vkCode);
LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);
DWORD WINAPI StartHookLoop(LPVOID lpParam);