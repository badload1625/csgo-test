#pragma once
#include <Windows.h>
#include <cstdint>
#include "offsets.hpp"

struct Vector3 { float x, y, z; };

class CBaseEntity {
public:
    template<typename T>
    T Read(uintptr_t off) const {
        return *reinterpret_cast<const T*>(reinterpret_cast<uintptr_t>(this) + off);
    }

    int     Health()  { return Read<int>(offsets::m_iHealth); }
    int     Team()    { return Read<int>(offsets::m_iTeamNum); }
    bool    Dormant() { return Read<bool>(offsets::m_bDormant); }
    bool    Alive()   { return Read<uint8_t>(offsets::m_lifeState) == 0; }
    Vector3 Origin()  { return Read<Vector3>(offsets::m_vecOrigin); }

    // bone 8 = head
    Vector3 BonePos(int bone) {
        uintptr_t base = Read<uintptr_t>(offsets::m_dwBoneMatrix);
        if (!base) return {};
        return {
            *reinterpret_cast<float*>(base + 0x30 * bone + 0x0C),
            *reinterpret_cast<float*>(base + 0x30 * bone + 0x1C),
            *reinterpret_cast<float*>(base + 0x30 * bone + 0x2C)
        };
    }
};
