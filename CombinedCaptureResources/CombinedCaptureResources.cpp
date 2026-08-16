// Preserve captured-base resources before adding the capturing unit's supplies.

#include "../PluginApi.h"

extern "C" BOOL __cdecl GameTweaks_Initialize(const GameTweaksHost* host) {
    if (!host || host->size != sizeof(GameTweaksHost) ||
        host->version != GAMETWEAKS_API_VERSION)
        return FALSE;

    static const GameTweaksPatch patches[] = {
        { 0x004B32DE,
          { 0x8B, 0xC8, 0x0F, 0xAF, 0xCD },
          { 0x8B, 0xF0, 0x57, 0xEB, 0x12 },
          5, "preserve_captured_base_gold" },
        { 0x004B3310,
          { 0x8B, 0xC8, 0x0F, 0xAF, 0xCD },
          { 0x8B, 0xF0, 0x57, 0xEB, 0x12 },
          5, "preserve_captured_base_food" },
        { 0x004B338C,
          { 0x8B, 0xD0, 0x0F, 0xAF, 0xD5 },
          { 0x8B, 0xF0, 0x57, 0xEB, 0x0D },
          5, "preserve_captured_base_equipment" },
    };
    return host->ApplyPatches(
        "Combined Capture Resources", patches,
        sizeof(patches) / sizeof(patches[0]));
}
