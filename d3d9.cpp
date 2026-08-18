// GameTweaks - d3d9.dll proxy and plugin host for RTK11 PUK

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "PluginApi.h"

typedef void* (WINAPI *Direct3DCreate9_t)(UINT);

struct PatchRange {
    DWORD start;
    DWORD end;
    const char* owner;
};

static INIT_ONCE g_initOnce = INIT_ONCE_STATIC_INIT;
static Direct3DCreate9_t g_direct3DCreate9 = NULL;
static char g_logPath[MAX_PATH];
static DWORD g_imageStart = 0;
static DWORD g_imageEnd = 0;
static PatchRange g_patchRanges[256];
static SIZE_T g_patchRangeCount = 0;

static void __cdecl Log(const char* format, ...) {
    FILE* file = NULL;
    fopen_s(&file, g_logPath, "a");
    if (!file) return;
    va_list args;
    va_start(args, format);
    vfprintf(file, format, args);
    va_end(args);
    fclose(file);
}

static bool WriteMemory(DWORD address, const BYTE* bytes, SIZE_T length, const char* owner) {
    DWORD oldProtection;
    BYTE* target = (BYTE*)address;
    if (!VirtualProtect(target, length, PAGE_EXECUTE_READWRITE, &oldProtection)) {
        Log("ERROR: VirtualProtect failed for 0x%08X (%s, error %lu).\n",
            address, owner, GetLastError());
        return false;
    }
    memcpy(target, bytes, length);
    DWORD unused;
    if (!VirtualProtect(target, length, oldProtection, &unused))
        Log("WARNING: protection restore failed for 0x%08X (%s, error %lu).\n",
            address, owner, GetLastError());
    if (!FlushInstructionCache(GetCurrentProcess(), target, length))
        Log("WARNING: instruction-cache flush failed for 0x%08X (%s, error %lu).\n",
            address, owner, GetLastError());
    return true;
}

static bool __cdecl ApplyPatches(
    const char* owner, const GameTweaksPatch* patches, SIZE_T count) {
    if (!owner || !patches || !count ||
        count > sizeof(g_patchRanges) / sizeof(g_patchRanges[0]) - g_patchRangeCount) {
        Log("ERROR: invalid patch request from %s.\n", owner ? owner : "unknown plugin");
        return false;
    }

    for (SIZE_T i = 0; i < count; ++i) {
        const GameTweaksPatch& patch = patches[i];
        if (!patch.length || patch.length > GAMETWEAKS_MAX_PATCH_LENGTH ||
            patch.address < g_imageStart || patch.address > g_imageEnd - patch.length) {
            Log("ERROR: invalid patch range 0x%08X from %s.\n", patch.address, owner);
            return false;
        }
        if (memcmp((const void*)patch.address, patch.expected, patch.length) != 0) {
            Log("ERROR: unexpected bytes at 0x%08X (%s: %s).\n", patch.address,
                owner, patch.description ? patch.description : "unnamed patch");
            return false;
        }
        DWORD end = patch.address + (DWORD)patch.length;
        for (SIZE_T j = 0; j < g_patchRangeCount; ++j) {
            if (patch.address < g_patchRanges[j].end && end > g_patchRanges[j].start) {
                Log("ERROR: patch conflict at 0x%08X between %s and %s.\n",
                    patch.address, owner, g_patchRanges[j].owner);
                return false;
            }
        }
        for (SIZE_T j = 0; j < i; ++j) {
            DWORD priorEnd = patches[j].address + (DWORD)patches[j].length;
            if (patch.address < priorEnd && end > patches[j].address) {
                Log("ERROR: overlapping patches at 0x%08X from %s.\n", patch.address, owner);
                return false;
            }
        }
    }

    SIZE_T applied = 0;
    for (; applied < count; ++applied) {
        if (!WriteMemory(patches[applied].address, patches[applied].replacement,
                         patches[applied].length, owner)) {
            while (applied) {
                --applied;
                if (!WriteMemory(patches[applied].address, patches[applied].expected,
                                 patches[applied].length, owner))
                    Log("ERROR: rollback failed at 0x%08X (%s).\n",
                        patches[applied].address, owner);
            }
            return false;
        }
    }

    for (SIZE_T i = 0; i < count; ++i) {
        g_patchRanges[g_patchRangeCount].start = patches[i].address;
        g_patchRanges[g_patchRangeCount].end = patches[i].address + (DWORD)patches[i].length;
        g_patchRanges[g_patchRangeCount].owner = owner;
        ++g_patchRangeCount;
        if (patches[i].description)
            Log("Patch: 0x%08X %s (%s).\n", patches[i].address,
                patches[i].description, owner);
    }
    return true;
}

extern "C" __declspec(dllexport)
void* WINAPI Direct3DCreate9(UINT SDKVersion) {
    BOOL pending;
    if (!InitOnceBeginInitialize(&g_initOnce, 0, &pending, NULL)) return NULL;
    if (pending) {
        char gameDirectory[MAX_PATH];
        DWORD length = GetModuleFileNameA(NULL, gameDirectory, MAX_PATH);
        char* slash = length && length < MAX_PATH ? strrchr(gameDirectory, '\\') : NULL;
        if (slash) {
            slash[1] = 0;
            char modDirectory[MAX_PATH];
            sprintf_s(modDirectory, "%srtk11_mod", gameDirectory);
            CreateDirectoryA(modDirectory, NULL);
            sprintf_s(g_logPath, "%s\\GameTweaks.log", modDirectory);

            char systemD3D9[MAX_PATH];
            UINT systemLength = GetSystemDirectoryA(systemD3D9, MAX_PATH);
            if (systemLength > 0 && systemLength < MAX_PATH &&
                strcat_s(systemD3D9, "\\d3d9.dll") == 0) {
                HMODULE realD3D9 = LoadLibraryA(systemD3D9);
                if (realD3D9)
                    g_direct3DCreate9 =
                        (Direct3DCreate9_t)GetProcAddress(realD3D9, "Direct3DCreate9");
            }

            Log("=== GameTweaks plugin host loaded ===\n");
            HMODULE executable = GetModuleHandleA(NULL);
            IMAGE_DOS_HEADER* dos = (IMAGE_DOS_HEADER*)executable;
            IMAGE_NT_HEADERS32* nt = dos && dos->e_magic == IMAGE_DOS_SIGNATURE
                ? (IMAGE_NT_HEADERS32*)((BYTE*)executable + dos->e_lfanew) : NULL;
            if ((DWORD)executable != 0x00400000 || !nt ||
                nt->Signature != IMAGE_NT_SIGNATURE ||
                nt->FileHeader.TimeDateStamp != 0x45A35E5D ||
                nt->OptionalHeader.SizeOfImage != 0x09883000) {
                Log("ERROR: unsupported san11pk.exe version. No plugins loaded.\n");
            } else {
                g_imageStart = (DWORD)executable;
                g_imageEnd = g_imageStart + nt->OptionalHeader.SizeOfImage;
                const GameTweaksHost host = {
                    sizeof(GameTweaksHost), GAMETWEAKS_API_VERSION, executable, nt,
                    ApplyPatches, Log
                };
                struct PluginSpec {
                    const char* relativePath;
                    const char* name;
                };
                static const PluginSpec plugins[] = {
                    { "KeepBuildings\\KeepBuildings.dll", "Keep Buildings" },
                    { "InstantDomesticConstruction\\InstantDomesticConstruction.dll",
                      "Instant Domestic Construction" },
                    { "LuBuArsenal\\LuBuArsenal.dll", "Lu Bu Arsenal" },
                    { "RecruitWithoutPenalties\\RecruitWithoutPenalties.dll",
                      "Recruit Without Penalties" },
                    { "OneAPRewards\\OneAPRewards.dll", "One AP Rewards" },
                    { "ExpandedResourceLimits\\ExpandedResourceLimits.dll",
                      "Expanded Resource Limits" },
                    { "CombinedCaptureResources\\CombinedCaptureResources.dll",
                      "Combined Capture Resources" },
                    { "ClaimEliminatedForceBases\\ClaimEliminatedForceBases.dll",
                      "Claim Eliminated Force Bases" },
                    { "FullUnitLoot\\FullUnitLoot.dll", "Full Unit Loot" },
                    { "EnhancedContinuousAttack\\EnhancedContinuousAttack.dll",
                      "Enhanced Continuous Attack" },
                    { "ExpandedMeleeTactics\\ExpandedMeleeTactics.dll",
                      "Expanded Melee Tactics" },
                };
                for (SIZE_T i = 0; i < sizeof(plugins) / sizeof(plugins[0]); ++i) {
                    char pluginPath[MAX_PATH];
                    sprintf_s(pluginPath, "%s\\%s", modDirectory, plugins[i].relativePath);
                    if (GetFileAttributesA(pluginPath) == INVALID_FILE_ATTRIBUTES) {
                        Log("%s: disabled (DLL not found).\n", plugins[i].name);
                        continue;
                    }
                    HMODULE plugin = LoadLibraryExA(
                        pluginPath, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
                    if (!plugin) {
                        Log("ERROR: could not load %s (error %lu).\n",
                            plugins[i].name, GetLastError());
                        continue;
                    }
                    GameTweaksInitialize_t initialize = (GameTweaksInitialize_t)
                        GetProcAddress(plugin, "GameTweaks_Initialize");
                    if (!initialize) {
                        Log("ERROR: %s has no GameTweaks_Initialize export.\n",
                            plugins[i].name);
                        continue;
                    }
                    Log(initialize(&host) ? "%s: loaded.\n" : "%s: initialization failed safely.\n",
                        plugins[i].name);
                }
            }
        }
        InitOnceComplete(&g_initOnce, 0, NULL);
    }
    return g_direct3DCreate9 ? g_direct3DCreate9(SDKVersion) : NULL;
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) DisableThreadLibraryCalls(module);
    return TRUE;
}
