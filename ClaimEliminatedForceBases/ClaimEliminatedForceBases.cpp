// Transfer an eliminated force's remaining ports and gates to its conqueror.

#include <string.h>
#include "../PluginApi.h"

typedef BOOL (__cdecl *IsValid_t)(void*);
typedef void* (__thiscall *GetFacility_t)(void*, int);
typedef int (__thiscall *GetFacilityId_t)(void*, void*);
typedef int (__thiscall *GetFacilityOwner_t)(void*);
typedef int (__thiscall *GetFacilityResource_t)(void*);
typedef int (__thiscall *GetFacilityEquipment_t)(void*, int);
typedef void (__thiscall *SetFacilityResource_t)(void*, int);
typedef void (__thiscall *SetFacilityEquipment_t)(void*, int, int);
typedef void (__thiscall *AssignFacility_t)(void*, void*, int);
typedef void (__thiscall *ClearFacility_t)(void*, void*);

static int g_claimForceId = -1;
static int g_claimDistrictId = -1;

static void __fastcall RecordLastCityConqueror(
    void* context, void*, void* facility, int districtId) {
    int oldForceId = ((GetFacilityOwner_t)0x00487EB0)(facility);
    int facilityId = ((GetFacilityId_t)0x00491770)((void*)0x07201958, facility);
    ((AssignFacility_t)0x004AD550)(context, facility, districtId);
    if (facilityId < 0 || facilityId > 0x29) return;

    int newForceId = ((GetFacilityOwner_t)0x00487EB0)(facility);
    if (oldForceId < 0 || newForceId < 0 || oldForceId == newForceId) return;

    for (int id = 0; id < 0x2A; ++id) {
        void* city = ((GetFacility_t)0x00490D00)((void*)0x07201958, id);
        if (((IsValid_t)0x0047A630)(city) &&
            ((GetFacilityOwner_t)0x00487EB0)(city) == oldForceId)
            return;
    }
    g_claimForceId = oldForceId;
    g_claimDistrictId = districtId;
}

static void __fastcall ClearFacilityPreservingResources(
    void* context, void*, void* facility) {
    int id = ((GetFacilityId_t)0x00491770)((void*)0x07201958, facility);
    if (id < 0x2A || id > 0x56) {
        ((ClearFacility_t)0x004AE0A0)(context, facility);
        return;
    }

    int oldForceId = ((GetFacilityOwner_t)0x00487EB0)(facility);
    int gold = ((GetFacilityResource_t)0x00486C80)(facility);
    int food = ((GetFacilityResource_t)0x00486DF0)(facility);
    int equipment[12];
    for (int type = 0; type < 12; ++type)
        equipment[type] = ((GetFacilityEquipment_t)0x00486950)(facility, type);

    ((ClearFacility_t)0x004AE0A0)(context, facility);

    ((SetFacilityResource_t)0x00487310)(facility, gold);
    ((SetFacilityResource_t)0x004873F0)(facility, food);
    for (int type = 0; type < 12; ++type)
        ((SetFacilityEquipment_t)0x004874D0)(facility, type, equipment[type]);
    if (oldForceId == g_claimForceId && g_claimDistrictId >= 0)
        ((AssignFacility_t)0x004AD550)(context, facility, g_claimDistrictId);
}

static __declspec(naked) void FinishForceElimination() {
    __asm {
        mov g_claimForceId, -1
        mov g_claimDistrictId, -1
        add esp, 34h
        ret 8
    }
}

static void SetRelativeTarget(GameTweaksPatch* patch, const void* target) {
    DWORD relative = (DWORD)target - (patch->address + 5);
    memcpy(patch->replacement + 1, &relative, sizeof(relative));
}

extern "C" BOOL __cdecl GameTweaks_Initialize(const GameTweaksHost* host) {
    if (!host || host->size != sizeof(GameTweaksHost) ||
        host->version != GAMETWEAKS_API_VERSION)
        return FALSE;

    GameTweaksPatch patches[] = {
        { 0x004B4307,
          { 0xE8, 0x44, 0x92, 0xFF, 0xFF },
          { 0xE8 },
          5, "record_last_city_conqueror" },
        { 0x004B78AA,
          { 0xE8, 0xF1, 0x67, 0xFF, 0xFF },
          { 0xE8 },
          5, "preserve_and_claim_eliminated_force_bases" },
        { 0x004B78E6,
          { 0x83, 0xC4, 0x34, 0xC2, 0x08 },
          { 0xE9 },
          5, "finish_eliminated_force_base_claim" },
    };
    SetRelativeTarget(&patches[0], &RecordLastCityConqueror);
    SetRelativeTarget(&patches[1], &ClearFacilityPreservingResources);
    SetRelativeTarget(&patches[2], &FinishForceElimination);
    return host->ApplyPatches("Claim Eliminated Force Bases", patches,
        sizeof(patches) / sizeof(patches[0]));
}
