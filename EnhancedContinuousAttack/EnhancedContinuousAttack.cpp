// Make Continuous Attack activate for normal attacks and tactics at 100% probability.

#include <string.h>
#include "../PluginApi.h"

static __declspec(naked) void RouteTacticToContinuousAttack() {
    __asm {
        cmp dword ptr [ebp + 0Ch], 2
        je finish_attack
        cmp eax, 9
        jl repeat_attack
        cmp eax, 0Bh
        jg repeat_attack
        push 005864D3h
        ret
    repeat_attack:
        push 00586EBFh
        ret
    finish_attack:
        push 005870E7h
        ret
    }
}

static __declspec(naked) void ContinueAfterTacticDuelCheck() {
    __asm {
        test eax, eax
        jne finish_attack
        push 00586EBFh
        ret
    finish_attack:
        push 005870E7h
        ret
    }
}

static __declspec(naked) void ReuseOriginalTactic() {
    __asm {
        push 0
        push ecx
        push dword ptr [esp + 538h]
        push 00586F42h
        ret
    }
}

static __declspec(naked) void ChargeWillOnlyOnce() {
    __asm {
        cmp dword ptr [ebp + 0Ch], 2
        je repeated_attack
        mov eax, 005A31D0h
        call eax
        push 005861E8h
        ret
    repeated_attack:
        add esp, 8
        push 005861F8h
        ret
    }
}

static void SetRelativeJump(GameTweaksPatch* patch, const void* target) {
    DWORD relative = (DWORD)target - (patch->address + 5);
    patch->replacement[0] = 0xE9;
    memcpy(patch->replacement + 1, &relative, sizeof(relative));
}

extern "C" BOOL __cdecl GameTweaks_Initialize(const GameTweaksHost* host) {
    if (!host || host->size != sizeof(GameTweaksHost) ||
        host->version != GAMETWEAKS_API_VERSION)
        return FALSE;

    GameTweaksPatch patches[] = {
        { 0x005864C1,
          { 0x83, 0xF8, 0x09, 0x0F, 0x8C },
          { 0xE9 },
          5, "route_tactics_to_continuous_attack" },
        { 0x00586515,
          { 0xE9, 0xCD, 0x0B, 0x00, 0x00 },
          { 0xE9 },
          5, "continue_after_tactic_duel_check" },
        { 0x00586F0E,
          { 0x6A, 0x32 },
          { 0x6A, 0x64 },
          2, "continuous_attack_probability_100_percent" },
        { 0x00586F3D,
          { 0x6A, 0x00, 0x51, 0x6A, 0xFF },
          { 0xE9 },
          5, "repeat_original_tactic" },
        { 0x005861E3,
          { 0xE8, 0xE8, 0xCF, 0x01, 0x00 },
          { 0xE9 },
          5, "charge_tactic_will_once" },
    };
    SetRelativeJump(&patches[0], &RouteTacticToContinuousAttack);
    SetRelativeJump(&patches[1], &ContinueAfterTacticDuelCheck);
    SetRelativeJump(&patches[3], &ReuseOriginalTactic);
    SetRelativeJump(&patches[4], &ChargeWillOnlyOnce);
    return host->ApplyPatches("Enhanced Continuous Attack", patches,
        sizeof(patches) / sizeof(patches[0]));
}
