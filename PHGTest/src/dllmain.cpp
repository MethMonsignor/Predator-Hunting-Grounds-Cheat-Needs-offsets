#include <Windows.h>
#include "ImGuiOverlay.h"

DWORD WINAPI MainThread(LPVOID) {
    StartOverlayLoop(); // Launch ImGui overlay
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, MainThread, nullptr, 0, nullptr);
    }
    return TRUE;
}
