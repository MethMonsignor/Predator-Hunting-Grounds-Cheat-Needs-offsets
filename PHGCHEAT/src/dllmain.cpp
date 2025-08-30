#include <Windows.h>
#include "ImGuiOverlay.h"

DWORD WINAPI OverlayThread(LPVOID lpParam) {
    while (true) {
        RenderOverlay();
        Sleep(16); // ~60 FPS
    }
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    if (ul_reason_for_call == DLL_PROCESS_ATTACH) {
        CreateThread(nullptr, 0, OverlayThread, nullptr, 0, nullptr);
    }
    return TRUE;
}
