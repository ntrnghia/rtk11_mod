// Complete domestic facilities immediately while preserving normal finalization.

#include <string.h>
#include "../PluginApi.h"

static void __fastcall FinishDomesticConstruction(void* manager, void*, void* order) {
    DWORD position = *(DWORD*)((BYTE*)order + 0x14);
    ((void (__thiscall*)(void*, void*))0x004A06C0)(manager, order);
    short x = (short)position;
    short y = (short)(position >> 16);
    if (x >= 0 && x < 200 && y >= 0 && y < 200) {
        void* facility = ((void* (__thiscall*)(void*))0x00483B20)(
            (void*)(0x06FB0E68 + (x * 200 + y) * 20));
        if (facility)
            ((void (__thiscall*)(void*, void*))0x004A1880)(manager, facility);
    }
}

extern "C" BOOL __cdecl GameTweaks_Initialize(const GameTweaksHost* host) {
    if (!host || host->size != sizeof(GameTweaksHost) ||
        host->version != GAMETWEAKS_API_VERSION)
        return FALSE;

    GameTweaksPatch patches[] = {
        { 0x005BB2E0,
          { 0x8B, 0x44, 0x24, 0x04 },
          { 0x33, 0xC0, 0xC3, 0x90 },
          4, "zero_domestic_construction_time" },
        { 0x005BB797,
          { 0xE8, 0x34, 0xFA, 0xFF, 0xFF },
          { 0xB8, 0xFF, 0x7F, 0x00, 0x00 },
          5, "instant_domestic_construction" },
        { 0x005B93D8,
          { 0xE8, 0xE3, 0x72, 0xEE, 0xFF },
          { 0xE8 },
          5, "finish_domestic_construction" },
    };
    DWORD relative = (DWORD)&FinishDomesticConstruction - (patches[2].address + 5);
    memcpy(patches[2].replacement + 1, &relative, sizeof(relative));
    return host->ApplyPatches("Instant Domestic Construction", patches,
        sizeof(patches) / sizeof(patches[0]));
}
