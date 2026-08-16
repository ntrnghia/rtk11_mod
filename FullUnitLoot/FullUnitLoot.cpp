// Transfer all gold and food from a defeated enemy unit to the killing unit.

#include "../PluginApi.h"

extern "C" BOOL __cdecl GameTweaks_Initialize(const GameTweaksHost* host) {
    if (!host || host->size != sizeof(GameTweaksHost) ||
        host->version != GAMETWEAKS_API_VERSION)
        return FALSE;

    static const GameTweaksPatch patches[] = {
        { 0x004BECB1,
          { 0xE1, 0x00, 0x00, 0x00 },
          { 0x00, 0x00, 0x00, 0x00 },
          4, "allow_remote_unit_loot" },
        { 0x004BECE1, { 0xD1, 0xE8 }, { 0x90, 0x90 }, 2,
          "loot_all_unit_gold" },
        { 0x004BECF5, { 0xC1, 0xE8, 0x02 }, { 0x90, 0x90, 0x90 }, 3,
          "loot_all_unit_food" },
    };
    return host->ApplyPatches(
        "Full Unit Loot", patches,
        sizeof(patches) / sizeof(patches[0]));
}
