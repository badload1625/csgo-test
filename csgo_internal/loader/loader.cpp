#include <Windows.h>
#include <TlHelp32.h>
#include <iostream>
#include <filesystem>

static DWORD GetProcessId(const wchar_t* name) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W pe{ .dwSize = sizeof(pe) };
    DWORD pid = 0;
    if (Process32FirstW(snap, &pe)) {
        do {
            if (!_wcsicmp(pe.szExeFile, name)) { pid = pe.th32ProcessID; break; }
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return pid;
}

static bool Inject(DWORD pid, const std::wstring& dll) {
    HANDLE h = OpenProcess(PROCESS_VM_WRITE | PROCESS_VM_OPERATION | PROCESS_CREATE_THREAD, 0, pid);
    if (!h) return false;
    size_t len = (dll.size() + 1) * sizeof(wchar_t);
    void* mem = VirtualAllocEx(h, 0, len, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    WriteProcessMemory(h, mem, dll.c_str(), len, 0);
    HANDLE t = CreateRemoteThread(h, 0, 0,
        (LPTHREAD_START_ROUTINE)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "LoadLibraryW"),
        mem, 0, 0);
    WaitForSingleObject(t, 5000);
    CloseHandle(t);
    VirtualFreeEx(h, mem, 0, MEM_RELEASE);
    CloseHandle(h);
    return true;
}

int wmain() {
    wchar_t buf[MAX_PATH];
    GetModuleFileNameW(0, buf, MAX_PATH);
    std::wstring dll = std::filesystem::path(buf).parent_path() / L"cheat.dll";

    DWORD last = 0;
    std::wcout << L"[*] csgo bekleniyor...\n";
    while (true) {
        DWORD pid = GetProcessId(L"csgo.exe");
        if (pid && pid != last) {
            Sleep(3000);
            Inject(pid, dll)
                ? std::wcout << L"[+] inject ok (pid=" << pid << L")\n"
                : std::wcout << L"[-] inject fail (" << GetLastError() << L")\n";
            last = pid;
        }
        if (!pid) last = 0;
        Sleep(1000);
    }
}
