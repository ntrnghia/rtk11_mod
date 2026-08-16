// Prevent Recruit from reducing city order or will.

#include "../PluginApi.h"

extern "C" BOOL __cdecl GameTweaks_Initialize(const GameTweaksHost* host) {
    if (!host || host->size != sizeof(GameTweaksHost) ||
        host->version != GAMETWEAKS_API_VERSION)
        return FALSE;

    static const GameTweaksPatch patches[] = {
        { 0x005C3BDF, { 0x85 }, { 0x84 }, 1, "recruits_use_current_will" },
        { 0x005C3BE7, { 0xD1, 0xE9 }, { 0x90, 0x90 }, 2,
          "do_not_halve_recruit_will" },
        { 0x005C3C22, { 0xF7, 0xD8 }, { 0x33, 0xC0 }, 2,
          "zero_recruit_order_loss" },
    };
    return host->ApplyPatches(
        "Recruit Without Penalties", patches,
        sizeof(patches) / sizeof(patches[0]));
}
