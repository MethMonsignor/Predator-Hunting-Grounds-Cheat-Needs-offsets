#include "UE4Scanner.h"
#include <Windows.h>
#include <Psapi.h>
#include <iostream>

bool CompareBytes(const BYTE* data, const char* pattern, const char* mask) {
    for (; *mask; ++pattern, ++mask, ++data) {
        if (*mask == 'x' && *pattern != *reinterpret_cast<const char*>(data)) return false;
    }
    return true;
}

uintptr_t FindPattern(const char* moduleName, const char* pattern, const char* mask) {
    MODULEINFO modInfo = { 0 };
    HMODULE hModule = GetModuleHandleA(moduleName);
    if (!hModule) return 0;

    GetModuleInformation(GetCurrentProcess(), hModule, &modInfo, sizeof(MODULEINFO));
    uintptr_t base = reinterpret_cast<uintptr_t>(modInfo.lpBaseOfDll);
    DWORD size = modInfo.SizeOfImage;

    for (DWORD i = 0; i < size; ++i) {
        if (CompareBytes(reinterpret_cast<BYTE*>(base + i), pattern, mask)) {
            std::cout << "[Scanner] Found pattern at: 0x" << std::hex << (base + i) << std::dec << "\n";
            return base + i;
        }
    }

    std::cout << "[Scanner] Pattern not found.\n";
    return 0;
}

uintptr_t FindAmmoOffset() {
    return FindPattern("PredatorHuntingGrounds.exe", "\x89\x??\x??\x??\x??\xE8\x??\x??\x??\x??", "x????x????");
}

uintptr_t FindRecoilOffset() {
    return FindPattern("PredatorHuntingGrounds.exe", "\xF3\x0F\x11\x??\x??\xF3\x0F\x10\x??", "xxxx?xxx?");
}
