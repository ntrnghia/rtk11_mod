// Complete domestic construction, upgrades, outfitting, and Research commands immediately.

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

static void ResetOfficerAvailability(void* officer) {
    if (!officer)
        return;
    ((void (__thiscall*)(void*, void*, int))0x004A5600)(
        (void*)0x0799895C, officer, 0);
    ((void (__thiscall*)(void*, void*, int))0x004A5660)(
        (void*)0x0799895C, officer, 0);
}

static void ReleaseOfficer(void* officer) {
    if (!officer)
        return;
    ((void (__thiscall*)(void*, void*))0x004A5780)((void*)0x0799895C, officer);
    ResetOfficerAvailability(officer);
}

static void __fastcall FinishDomesticUpgrade(void* manager, void*, void* order) {
    void* officer = *(void**)((BYTE*)order + 4);
    if (officer) {
        int facilityId = ((int (__thiscall*)(void*, int))0x004897B0)(officer, 0);
        if (facilityId >= 0 && facilityId <= 0x3FFF) {
            void* facility = ((void* (__thiscall*)(void*, int))0x00490D00)(
                (void*)0x07201958, facilityId);
            if (facility) {
                ((int (__thiscall*)(void*, void*, int))0x004AE360)(
                    (void*)0x0799895C, facility, 0x7FFF);
                ((int (__cdecl*)(void*))0x005D6B30)(officer);
            }
        }
    }
    ((void (__thiscall*)(void*, void*))0x004A06C0)(manager, order);
    ReleaseOfficer(officer);
}

static void __fastcall FinishOutfit(void* manager, void*, void* order) {
    void* officers[] = {
        *(void**)((BYTE*)order + 4),
        *(void**)((BYTE*)order + 8),
        *(void**)((BYTE*)order + 12),
    };
    int equipment = *(int*)((BYTE*)order + 16);
    void* city = ((void* (__thiscall*)(void*))0x004866F0)(*(void**)order);
    ((void (__thiscall*)(void*, void*))0x004A06C0)(manager, order);
    if (equipment > 4 && city && officers[0])
        ((int (__cdecl*)(void*, void*, int))0x005C5E10)(
            officers[0], city, equipment);
    for (int i = 0; i < 3; ++i)
        ReleaseOfficer(officers[i]);
}

static void __fastcall FinishResearch(void* manager, void*, void* order) {
    void* officers[] = {
        *(void**)((BYTE*)order + 4),
        *(void**)((BYTE*)order + 8),
        *(void**)((BYTE*)order + 12),
    };
    int facilityId = ((int (__thiscall*)(void*, void*))0x00491770)(
        (void*)0x07201958, *(void**)order);
    void* base = ((void* (__thiscall*)(void*, int))0x00490A10)(
        (void*)0x07201958, facilityId);
    int technique = *(int*)((BYTE*)order + 16);
    ((void (__thiscall*)(void*, void*))0x004A06C0)(manager, order);
    if (officers[0] && base &&
        ((int (__cdecl*)(void*, void*, int))0x005D7A90)(
            officers[0], base, technique)) {
        for (int i = 0; i < 3; ++i)
            ResetOfficerAvailability(officers[i]);
    }
}

static void __fastcall FinishAbilityResearch(void* manager, void*, void* order) {
    void* facility = *(void**)order;
    void* district = ((void* (__thiscall*)(void*, int))0x00490AA0)(
        (void*)0x07201958,
        ((int (__thiscall*)(void*))(*(void***)facility)[16])(facility));
    ((void (__thiscall*)(void*, void*))0x004A06C0)(manager, order);
    if (district)
        ((int (__cdecl*)(void*))0x005CE600)(district);
}

static void FinishAbilityUse(void* manager, void* order,
                             int (__cdecl* complete)(void*, int)) {
    void* officer = *(void**)((BYTE*)order + 4);
    ((void (__thiscall*)(void*, void*))0x004A06C0)(manager, order);
    if (officer && complete(officer, *(int*)((BYTE*)order + 8)))
        ResetOfficerAvailability(officer);
}

static void __fastcall FinishStatAbilityUse(void* manager, void*, void* order) {
    FinishAbilityUse(manager, order,
        (int (__cdecl*)(void*, int))0x005D91A0);
}

static void __fastcall FinishAptitudeAbilityUse(void* manager, void*, void* order) {
    FinishAbilityUse(manager, order,
        (int (__cdecl*)(void*, int))0x005DA0C0);
}

static void __fastcall FinishSkillAbilityUse(void* manager, void*, void* order) {
    FinishAbilityUse(manager, order,
        (int (__cdecl*)(void*, int))0x005DA9E0);
}

static void SetRelativeCall(GameTweaksPatch* patch, const void* target) {
    DWORD relative = (DWORD)target - (patch->address + 5);
    patch->replacement[0] = 0xE8;
    memcpy(patch->replacement + 1, &relative, sizeof(relative));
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
        { 0x0057D463,
          { 0xE8, 0x48, 0x95, 0x05, 0x00 },
          { 0x33, 0xC0, 0x90, 0x90, 0x90 },
          5, "zero_domestic_upgrade_ui_time" },
        { 0x0060F10A,
          { 0xE8, 0xA1, 0x78, 0xFC, 0xFF },
          { 0x33, 0xC0, 0x90, 0x90, 0x90 },
          5, "zero_domestic_upgrade_description_time" },
        { 0x005B9A48,
          { 0xE8, 0x73, 0x6C, 0xEE, 0xFF },
          { 0xE8 },
          5, "finish_domestic_upgrade" },
        { 0x005C6CA0,
          { 0x83, 0xEC, 0x08, 0x55 },
          { 0x33, 0xC0, 0xC3, 0x90 },
          4, "zero_outfit_time" },
        { 0x005B9438,
          { 0xE8, 0x83, 0x72, 0xEE, 0xFF },
          { 0xE8 },
          5, "finish_outfit" },
        { 0x005D7DD0,
          { 0x51, 0x57, 0x8B, 0x7C },
          { 0x33, 0xC0, 0xC3, 0x90 },
          4, "zero_research_time" },
        { 0x005B94C8,
          { 0xE8, 0xF3, 0x71, 0xEE, 0xFF },
          { 0xE8 },
          5, "finish_research" },
        { 0x007ECBD4,
          { 0x25, 0x64, 0x20, 0x4D, 0x6F },
          { 0x30, 0x44, 0x00, 0x00, 0x00 },
          5, "zero_ability_research_ui_time" },
        { 0x005CEC6D,
          { 0x0F, 0xBE, 0x56, 0x60 },
          { 0x33, 0xD2, 0x90, 0x90 },
          4, "zero_ability_research_message_time" },
        { 0x005B9A78,
          { 0xE8, 0x43, 0x6C, 0xEE, 0xFF },
          { 0xE8 },
          5, "finish_ability_research" },
        { 0x00611E53,
          { 0x6A, 0x1E },
          { 0x6A, 0x00 },
          2, "zero_stat_ability_use_ui_time" },
        { 0x00613503,
          { 0x6A, 0x1E },
          { 0x6A, 0x00 },
          2, "zero_aptitude_ability_use_ui_time" },
        { 0x0061408D,
          { 0x6A, 0x1E },
          { 0x6A, 0x00 },
          2, "zero_skill_ability_use_ui_time" },
        { 0x005D99C2,
          { 0x6A, 0x1E },
          { 0x6A, 0x00 },
          2, "zero_stat_ability_use_message_time" },
        { 0x005DA7DB,
          { 0x6A, 0x1E },
          { 0x6A, 0x00 },
          2, "zero_aptitude_ability_use_message_time" },
        { 0x005DB002,
          { 0x6A, 0x1E },
          { 0x6A, 0x00 },
          2, "zero_skill_ability_use_message_time" },
        { 0x005B9AA8,
          { 0xE8, 0x13, 0x6C, 0xEE, 0xFF },
          { 0xE8 },
          5, "finish_stat_ability_use" },
        { 0x005B9AD8,
          { 0xE8, 0xE3, 0x6B, 0xEE, 0xFF },
          { 0xE8 },
          5, "finish_aptitude_ability_use" },
        { 0x005B9B08,
          { 0xE8, 0xB3, 0x6B, 0xEE, 0xFF },
          { 0xE8 },
          5, "finish_skill_ability_use" },
    };
    SetRelativeCall(&patches[2], &FinishDomesticConstruction);
    SetRelativeCall(&patches[5], &FinishDomesticUpgrade);
    SetRelativeCall(&patches[7], &FinishOutfit);
    SetRelativeCall(&patches[9], &FinishResearch);
    SetRelativeCall(&patches[12], &FinishAbilityResearch);
    SetRelativeCall(&patches[19], &FinishStatAbilityUse);
    SetRelativeCall(&patches[20], &FinishAptitudeAbilityUse);
    SetRelativeCall(&patches[21], &FinishSkillAbilityUse);
    return host->ApplyPatches("Instant Domestic Construction", patches,
        sizeof(patches) / sizeof(patches[0]));
}
