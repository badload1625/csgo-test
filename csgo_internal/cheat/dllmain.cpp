#include <Windows.h>
#include <thread>
#include "core/cheat.hpp"

static bool g_run = false;
static HMODULE g_self = nullptr;

static void Main() {
    if (Cheat::Init()) {
        while (g_run && Cheat::Tick())
            Sleep(1);
    }
    Cheat::Shutdown();
    FreeLibraryAndExitThread(g_self, 0);
}

BOOL APIENTRY DllMain(HMODULE mod, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(mod);
        g_self = mod;
        g_run  = true;
        CloseHandle(CreateThread(0, 0, (LPTHREAD_START_ROUTINE)[](LPVOID) -> DWORD {
            Main(); return 0;
        }, 0, 0, 0));
    }
    return TRUE;
}
