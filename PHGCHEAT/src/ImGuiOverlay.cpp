#include "ImGuiOverlay.h"
#include "ThreatInjector.h"
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

static bool showOverlay = true;
static ThreatInjector injector;
static std::string playerId = "HERE";

void RenderOverlay() {
    if (!showOverlay) return;

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Sentinel Injector Console");

    ImGui::InputText("Player ID", &playerId);

    if (ImGui::Button("Unlimited Ammo")) injector.enableUnlimitedAmmo(playerId);
    if (ImGui::Button("No Recoil")) injector.enableNoRecoil(playerId);
    if (ImGui::Button("Speedhack x2")) injector.enableSpeedhack(playerId, 2.0f);
    if (ImGui::Button("Wallhack")) injector.enableWallhack(playerId);
    if (ImGui::Button("Aimbot")) injector.enableAimbot(playerId);
    if (ImGui::Button("God Mode")) injector.enableGodMode(playerId);

    ImGui::End();
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}
