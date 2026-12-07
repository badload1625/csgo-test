#pragma once
#include <cstdint>

// hazedumper'dan — build degisirse burasi guncellenir
// https://github.com/nicowillis/hazedumper
namespace offsets {
    constexpr uintptr_t dwLocalPlayer  = 0xDEC7BC;
    constexpr uintptr_t dwEntityList   = 0x4DF37DC;
    constexpr uintptr_t dwViewMatrix   = 0x4DF0DC4;

    constexpr uintptr_t m_iHealth      = 0x100;
    constexpr uintptr_t m_iTeamNum     = 0xF4;
    constexpr uintptr_t m_vecOrigin    = 0x138;
    constexpr uintptr_t m_bDormant     = 0xED;
    constexpr uintptr_t m_dwBoneMatrix = 0x26A8;
    constexpr uintptr_t m_lifeState    = 0x25F;
}
