#include "ThreatInjector.h"
#include "UE4Scanner.h"
#include "UE4Access.h"
#include <Windows.h>
#include <iostream>

void WritePatch(uintptr_t address, const BYTE* patch, SIZE_T size) {
    DWORD oldProtect;
    VirtualProtect((LPVOID)address, size, PAGE_EXECUTE_READWRITE, &oldProtect);
    memcpy((void*)address, patch, size);
    VirtualProtect((LPVOID)address, size, oldProtect, &oldProtect);
}

void ThreatInjector::enableUnlimitedAmmo(const std::string& playerId) {
    uintptr_t addr = FindAmmoOffset();
    if (addr) {
        BYTE patch[] = { 0x90, 0x90 };
        WritePatch(addr, patch, sizeof(patch));
        logInjection("UnlimitedAmmo", playerId);
    }
}

void ThreatInjector::enableNoRecoil(const std::string& playerId) {
    uintptr_t addr = FindRecoilOffset();
    if (addr) {
        BYTE patch[] = { 0x90, 0x90, 0x90, 0x90 };
        WritePatch(addr, patch, sizeof(patch));
        logInjection("NoRecoil", playerId);
    }
}

void ThreatInjector::enableGlowESP(const std::string& playerId) {
    UWorld* world = GetUWorld();
    auto actors = GetAllActors(world);

    for (AActor* actor : actors) {
        if (IsEnemy(actor)) {
            USkeletalMeshComponent* mesh = actor->GetMesh();
            if (mesh) {
                mesh->SetRenderCustomDepth(true);
                mesh->SetCustomDepthStencilValue(1);
            }
        }
    }

    logInjection("GlowESP", playerId);
}

void ThreatInjector::triggerAimlock(const std::string& playerId) {
    UWorld* world = GetUWorld();
    AActor* target = FindClosestVisibleEnemy(world);
    if (!target) return;

    FVector targetPos = GetBoneLocation(target, "head");
    FVector cameraPos = GetCameraLocation();
    FRotator aimRotation = (targetPos - cameraPos).Rotation();

    SetControlRotation(aimRotation);
    logInjection("Aimlock", playerId);
}

void ThreatInjector::logInjection(const std::string& threatName, const std::string& playerId) {
    std::cout << "[Audit] " << threatName << " activated for " << playerId << "\n";
}
