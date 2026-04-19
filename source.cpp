#include <Windows.h>
#include "core/globals.h"
#include "hooks/d3d11_hook.h"

/*
HYXD Internal - Messiah Engine
Basado en rdbo/ImGui-DirectX-11-Kiero-Hook por xo1337
Reestructurado para escalabilidad y mantenimiento.

Estructura del proyecto:
  core/       - Tipos, memoria, offsets, config, globals
  sdk/        - Acceso al engine (camera, entity, components)
  hooks/      - DX11 hook, entity hook
  features/   - ESP, Aimbot (logica de features)
  menu/       - GUI, theme, widgets
  utils/      - Debug console, Python console
  imgui/      - ImGui library
  kiero/      - Kiero + MinHook
*/

Vars* vars = new Vars();

extern "C" __declspec(dllexport) int NextHook(int code, WPARAM wParam, LPARAM lParam) { return CallNextHookEx(NULL, code, wParam, lParam); }

BOOL WINAPI DllMain(HMODULE hMod, DWORD dwReason, LPVOID lpReserved)
{
    if (dwReason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hMod);
        CloseHandle(CreateThread(0, 0, D3D11Hook::InitThread, 0, 0, 0));
    }
    return TRUE;
}
