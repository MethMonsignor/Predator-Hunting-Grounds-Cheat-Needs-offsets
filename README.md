## READ
The only thing left is to wire in actual UE4 offsets or SDK types for full runtime access. I genuinely can't be bothered to do this.

## **NO BYPASS NEEDED**
Easy Anti Cheat is a placebo, uninstall or disable it, and the game still launches as normal.

## Features
- Unlimited Ammo
- No Recoil
- Speedhack
- Wallhack
- Aimbot
- God Mode
- DX11 ImGui overlay

## Setup
1. Clone Dear ImGui into `/imgui`
2. Compile with Visual Studio or CMake (x64, DLL target)
3. Inject `yournamehere.dll` into game process using GH Injector or similar
4. Overlay appears in-game with toggles

## ImGui
Install Dear ImGui

Clone Dear ImGui

Include imgui/ in your project

Choose your renderer backend: DirectX9, DX11, OpenGL, Vulkan, etc.

Link against your game’s graphics API.

## Compile as DLL
Use Visual Studio or CMake:

mkdir build && cd build
cmake .. -G "Ninja"
ninja
Output: yourdesirednamehere.dll

## Inject into Game
Use your injector tool to load the DLL into your game. The overlay will appear in-game, letting you toggle live.
