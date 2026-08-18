// Reduce Reward's action-point cost from five to one per officer.

#include "../PluginApi.h"

static int __fastcall GetRewardCost(void*, void*) {
    return 1;
}

extern "C" BOOL __cdecl GameTweaks_Initialize(const GameTweaksHost* host) {
    if (!host || host->size != sizeof(GameTweaksHost) ||
        host->version != GAMETWEAKS_API_VERSION)
        return FALSE;

    GameTweaksPatch patches[] = {
        { 0x0084BD64, { 0x05, 0x00, 0x00, 0x00 },
          { 0x01, 0x00, 0x00, 0x00 }, 4, "use_one_ap_in_reward_window" },
        { 0x0084BD7C, { 0x70, 0x34, 0x57, 0x00 }, {}, 4,
          "return_one_ap_reward_cost" },
        { 0x005B5C83, { 0x80, 0x7F, 0x2C, 0x05 },
          { 0x80, 0x7F, 0x2C, 0x01 }, 4, "allow_reward_with_one_ap" },
        { 0x005B5D02, { 0x6A, 0x05 }, { 0x6A, 0x01 }, 2,
          "report_one_ap_reward_shortage" },
        { 0x005B5F76, { 0x8D, 0x14, 0xB6 }, { 0x8B, 0xD6, 0x90 }, 3,
          "charge_one_ap_per_reward" },
    };
    *reinterpret_cast<DWORD*>(patches[1].replacement) = (DWORD)&GetRewardCost;
    return host->ApplyPatches(
        "One AP Rewards", patches, sizeof(patches) / sizeof(patches[0]));
}
