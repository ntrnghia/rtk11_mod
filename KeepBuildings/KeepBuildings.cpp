// Keep finished domestic facilities when a city is captured.

#include "../PluginApi.h"

extern "C" BOOL __cdecl GameTweaks_Initialize(const GameTweaksHost* host) {
    if (!host || host->size != sizeof(GameTweaksHost) ||
        host->version != GAMETWEAKS_API_VERSION)
        return FALSE;

    static const GameTweaksPatch patches[] = {
        { 0x004B356C, { 0x7E }, { 0xEB }, 1, "keep_capture_facilities" },
    };
    return host->ApplyPatches(
        "Keep Buildings", patches, sizeof(patches) / sizeof(patches[0]));
}
