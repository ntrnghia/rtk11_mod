// LuBuArsenal - d3d9.dll proxy + HasSkill hook for RTK11 PUK
// Hooks the centralized HasSkill function to give Lu Bu ALL skills.
//
// The HasSkill function at 0x004890F0 checks if an officer has a specific skill:
//   bool __thiscall HasSkill(Person* this, int skillId)
//   - ecx = person pointer, [esp+4] = skill ID to check
//   - Returns true if person->skill (at offset 0xE8) == skillId
//
// Our hook: if the person is Lu Bu (identified by name), return true
// for any valid skill ID (0-99). Otherwise, behave like the original.

#include <windows.h>
#include <stdio.h>

static HMODULE  g_realD3D9 = NULL;
static FARPROC  pDirect3DCreate9 = NULL;

static void Log(const char* fmt, ...) {
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    char* slash = strrchr(path, '\\');
    if (slash) slash[1] = 0;
    strcat_s(path, MAX_PATH, "LuBuArsenal.log");
    FILE* f = NULL;
    fopen_s(&f, path, "a");
    if (!f) return;
    va_list ap; va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    va_end(ap);
    fclose(f);
}

// ---------------------------------------------------------------------------
// Game constants
// ---------------------------------------------------------------------------
static const DWORD HASKILL_ADDR = 0x004890F0;

// Person struct: skill is at offset 0xE8 (stored as int32)
// Name is at offset 0x04 (after vtable pointer): surname(5 bytes) + given(5 bytes)
// Lu Bu's name: "Lu\0\0\0" + "Bu\0\0\0"
static bool IsLuBu(void* person) {
    char* name = (char*)person + 0x04;
    return name[0] == 'L' && name[1] == 'u' && name[2] == 0 &&
           name[5] == 'B' && name[6] == 'u' && name[7] == 0;
}

// Lu Bu has ALL skills (0-99)

// ---------------------------------------------------------------------------
// Hook function: replaces HasSkill
// thiscall: ecx = person ptr, [esp+4] = skillId, callee cleans stack
// We use __fastcall: ecx = param1, edx = param2 (unused), stack = rest
// So: __fastcall (void* person, int /*unused*/, int skillId)
// ---------------------------------------------------------------------------
static bool __fastcall HasSkillHook(void* person, int /*unused_edx*/, int skillId) {
    // Validate skillId (original behavior)
    if (skillId < 0 || skillId > 99) return false;

    // Read the person's actual skill from the struct
    int personSkill = *(int*)((char*)person + 0xE8);

    // If this is Lu Bu, he has ALL skills
    if (IsLuBu(person)) {
        return true;
    }

    // Normal behavior: exact match
    return personSkill == skillId;
}

// ---------------------------------------------------------------------------
// Install hook: write JMP at the target function
// ---------------------------------------------------------------------------
static void InstallHook() {
    DWORD oldProtect;
    BYTE* target = (BYTE*)HASKILL_ADDR;

    // Original bytes: 8B 44 24 04 85 C0 7C 19 83 F8 63 7F 14 56 ...
    // We overwrite the first 6 bytes with: E9 XX XX XX XX 90 (jmp + nop)
    // Need 5 bytes for JMP, 1 byte NOP to align to instruction boundary

    DWORD hookAddr = (DWORD)&HasSkillHook;
    DWORD relAddr = hookAddr - (HASKILL_ADDR + 5);

    VirtualProtect(target, 6, PAGE_EXECUTE_READWRITE, &oldProtect);
    target[0] = 0xE9;  // JMP rel32
    *(DWORD*)(target + 1) = relAddr;
    target[5] = 0x90;  // NOP (was 0x85 = first byte of 'test eax, eax')
    VirtualProtect(target, 6, oldProtect, &oldProtect);

    // Flush instruction cache
    FlushInstructionCache(GetCurrentProcess(), target, 6);

    Log("Hook installed at 0x%08X -> 0x%08X (rel=0x%08X)\n",
        HASKILL_ADDR, hookAddr, relAddr);
}

// ---------------------------------------------------------------------------
// Initialization thread
// ---------------------------------------------------------------------------
static DWORD WINAPI InitThread(LPVOID) {
    Log("InitThread: installing HasSkill hook...\n");
    InstallHook();
    Log("HasSkill hook installed. Lu Bu now has ALL skills.\n");
    return 0;
}

// ---------------------------------------------------------------------------
// Proxy: Direct3DCreate9
// ---------------------------------------------------------------------------
typedef void* (WINAPI *Direct3DCreate9_t)(UINT);

extern "C" __declspec(dllexport)
void* WINAPI Direct3DCreate9(UINT SDKVersion) {
    static bool initialized = false;
    if (!initialized) {
        initialized = true;
        char sysPath[MAX_PATH];
        GetSystemDirectoryA(sysPath, MAX_PATH);
        strcat_s(sysPath, MAX_PATH, "\\d3d9.dll");
        g_realD3D9 = LoadLibraryA(sysPath);
        if (g_realD3D9) {
            pDirect3DCreate9 = GetProcAddress(g_realD3D9, "Direct3DCreate9");
        }
        // Install hook immediately (no need to wait — code is in .text, already mapped)
        CreateThread(NULL, 0, InitThread, NULL, 0, NULL);
    }
    if (pDirect3DCreate9) {
        return ((Direct3DCreate9_t)pDirect3DCreate9)(SDKVersion);
    }
    return NULL;
}

// ---------------------------------------------------------------------------
// DLL entry point
// ---------------------------------------------------------------------------
BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);
        Log("LuBuArsenal d3d9.dll loaded (HasSkill hook mode)\n");
    }
    return TRUE;
}
