#include "ImGuiOverlay.h"
#include "ThreatInjector.h"
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

static ThreatInjector injector;
static std::string playerId = "MethMonsignor";

void StartOverlayLoop() {
    while (true) {
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Sentinel Injector Console");

        ImGui::InputText("Player ID", &playerId);
        if (ImGui::Button("Unlimited Ammo")) injector.enableUnlimitedAmmo(playerId);
        if (ImGui::Button("No Recoil")) injector.enableNoRecoil(playerId);
        if (ImGui::Button("Glow ESP")) injector.enableGlowESP(playerId);
        if (ImGui::Button("Aimlock")) injector.triggerAimlock(playerId);

        ImGui::End();
        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        Sleep(16);
    }
}

