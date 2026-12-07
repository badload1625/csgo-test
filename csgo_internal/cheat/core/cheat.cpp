#include "cheat.hpp"
#include "interfaces.hpp"
#include "entities.hpp"
#include <Windows.h>

static uintptr_t clientBase = 0;

namespace Cheat {

bool Init() {
    for (int i = 0; i < 20; i++) {
        try { iface::Init(); break; }
        catch (...) { Sleep(500); }
        if (i == 19) return false;
    }
    clientBase = (uintptr_t)GetModuleHandleA("client.dll");
    return clientBase != 0;
}

bool Tick() {
    if (GetAsyncKeyState(VK_F9) & 1) return false; // F9 = unload

    uintptr_t localPlayer = *reinterpret_cast<uintptr_t*>(
        clientBase + offsets::dwLocalPlayer
    );
    if (!localPlayer) return true;

    auto* local  = reinterpret_cast<CBaseEntity*>(localPlayer);
    int   myTeam = local->Team();

    for (int i = 1; i < 65; i++) {
        uintptr_t entAddr = *reinterpret_cast<uintptr_t*>(
            clientBase + offsets::dwEntityList + i * 0x10
        );
        if (!entAddr) continue;

        auto* ent = reinterpret_cast<CBaseEntity*>(entAddr);
        if (ent->Dormant() || !ent->Alive()) continue;
        if (ent->Team() == myTeam) continue;

        // buradan ent->Origin(), ent->BonePos(8) vs.
        // ESP / triggerbot feature'lari buraya
    }

    return true;
}

void Shutdown() {}

} // namespace Cheat
