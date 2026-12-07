#pragma once
#include <Windows.h>
#include <stdexcept>
#include <string>

using CreateInterfaceFn = void*(*)(const char*, int*);

inline void* GetInterface(const char* mod, const char* name) {
    auto fn = (CreateInterfaceFn)GetProcAddress(GetModuleHandleA(mod), "CreateInterface");
    if (!fn) throw std::runtime_error(std::string("module not found: ") + mod);
    int rc; void* p = fn(name, &rc);
    if (!p || rc) throw std::runtime_error(std::string("interface not found: ") + name);
    return p;
}

namespace iface {
    inline void* engine  = nullptr;
    inline void* client  = nullptr;
    inline void* entList = nullptr;

    inline void Init() {
        engine  = GetInterface("engine.dll",  "VEngineClient013");
        client  = GetInterface("client.dll",  "VClient018");
        entList = GetInterface("client.dll",  "VClientEntityList003");
    }
}
