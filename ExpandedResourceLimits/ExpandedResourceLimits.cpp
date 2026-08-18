// Raise city and unit gold and food capacities to high, UI-safe finite limits.

#include <string.h>
#include "../PluginApi.h"

enum ResourceLimit {
    CITY_GOLD_LIMIT = 999999,
    CITY_FOOD_LIMIT = 9999999,
    COMBAT_GOLD_LIMIT = 99999,
    COMBAT_FOOD_LIMIT = 999999,
    TRANSPORT_GOLD_LIMIT = 999999,
    TRANSPORT_FOOD_LIMIT = 9999999,
};

static int UnitLimit(const BYTE* unit, int combatLimit, int transportLimit) {
    return *reinterpret_cast<const int*>(unit + 8) == 0
        ? combatLimit : transportLimit;
}

static void SetResource(BYTE* object, int offset, int value, int limit) {
    unsigned int bounded = static_cast<unsigned int>(value);
    *reinterpret_cast<int*>(object + offset) =
        bounded < static_cast<unsigned int>(limit) ? value : limit;
}

static int AddCityResource(BYTE* city, int amount, int offset, int limit) {
    if (!reinterpret_cast<BOOL (__cdecl*)(void*)>(0x0047A630)(city))
        return 0;
    int oldValue = *reinterpret_cast<int*>(city + offset);
    __int64 total = static_cast<__int64>(oldValue) + amount;
    int newValue = total <= 0 ? 0 : total >= limit ? limit : static_cast<int>(total);
    SetResource(city, offset, newValue, limit);
    return newValue - oldValue;
}

static int __fastcall GetUnitGoldLimit(const BYTE* unit, void*) {
    return UnitLimit(unit, COMBAT_GOLD_LIMIT, TRANSPORT_GOLD_LIMIT);
}

static int __fastcall GetUnitFoodLimit(const BYTE* unit, void*) {
    return UnitLimit(unit, COMBAT_FOOD_LIMIT, TRANSPORT_FOOD_LIMIT);
}

static void __fastcall SetUnitGold(BYTE* unit, void*, int value) {
    SetResource(unit, 0x1C, value,
        UnitLimit(unit, COMBAT_GOLD_LIMIT, TRANSPORT_GOLD_LIMIT));
}

static void __fastcall SetUnitFood(BYTE* unit, void*, int value) {
    SetResource(unit, 0x20, value,
        UnitLimit(unit, COMBAT_FOOD_LIMIT, TRANSPORT_FOOD_LIMIT));
}

static void __fastcall SetCityGold(BYTE* city, void*, int value) {
    SetResource(city, 0x44, value, CITY_GOLD_LIMIT);
}

static void __fastcall SetCityFood(BYTE* city, void*, int value) {
    SetResource(city, 0x48, value, CITY_FOOD_LIMIT);
}

static int __stdcall AddCityGold(BYTE* city, int amount) {
    return AddCityResource(city, amount, 0x44, CITY_GOLD_LIMIT);
}

static int __stdcall AddCityFood(BYTE* city, int amount) {
    return AddCityResource(city, amount, 0x48, CITY_FOOD_LIMIT);
}

static __declspec(naked) void ValidateUnitResources() {
    __asm {
        mov ecx, [ebx + 1Ch]
        cmp ecx, 0F423Fh
        jbe valid_gold
        xor edi, edi
        mov ecx, 0F423Fh
    valid_gold:
        cmp dword ptr [ebx + 8], 0
        jne store_gold
        cmp ecx, 1869Fh
        jbe store_gold
        mov ecx, 1869Fh
    store_gold:
        mov [ebx + 1Ch], ecx
        mov ecx, [ebx + 20h]
        cmp ecx, 098967Fh
        jbe valid_food
        xor edi, edi
        mov ecx, 098967Fh
    valid_food:
        mov edx, [ebx + 8]
        test edx, edx
        jne store_food
        cmp ecx, 0F423Fh
        jbe store_food
        mov ecx, 0F423Fh
    store_food:
        mov [ebx + 20h], ecx
        push 00497195h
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
        { 0x004957F0, { 0x8B, 0x41, 0x08, 0xF7, 0xD8 }, { 0xE9 }, 5,
          "get_high_unit_gold_limit" },
        { 0x00495810, { 0x8B, 0x41, 0x08, 0xF7, 0xD8 }, { 0xE9 }, 5,
          "get_high_unit_food_limit" },
        { 0x00496250, { 0x8B, 0x41, 0x08, 0x8B, 0x54 }, { 0xE9 }, 5,
          "set_high_unit_gold" },
        { 0x00496280, { 0x8B, 0x41, 0x08, 0x8B, 0x54 }, { 0xE9 }, 5,
          "set_high_unit_food" },
        { 0x00497113, { 0x8B, 0x4B, 0x1C, 0x23, 0xF8 }, { 0xE9 }, 5,
          "validate_high_unit_resources" },
        { 0x0047BCF0, { 0x8B, 0x44, 0x24, 0x04, 0x85 }, { 0xE9 }, 5,
          "set_high_city_gold" },
        { 0x0047BD20, { 0x8B, 0x44, 0x24, 0x04, 0x85 }, { 0xE9 }, 5,
          "set_high_city_food" },
        { 0x004B3BA0, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, { 0xE9 }, 5,
          "add_high_city_gold" },
        { 0x004B3C00, { 0x53, 0x8B, 0x5C, 0x24, 0x08 }, { 0xE9 }, 5,
          "add_high_city_food" },
        { 0x00647E2A, { 0x10, 0x27, 0x00, 0x00 }, { 0x9F, 0x86, 0x01, 0x00 }, 4,
          "high_combat_unit_gold_march_limit" },
        { 0x00647E3A, { 0x10, 0x27, 0x00, 0x00 }, { 0x9F, 0x86, 0x01, 0x00 }, 4,
          "high_combat_unit_gold_march_value" },
        { 0x005EFCEC, { 0x50, 0xC3, 0x00, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_combat_unit_food_ai_limit" },
        { 0x005EFCF3, { 0x50, 0xC3, 0x00, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_combat_unit_food_ai_value" },
        { 0x00647D8E, { 0x50, 0xC3, 0x00, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_combat_unit_food_march_limit" },
        { 0x00647D9E, { 0x50, 0xC3, 0x00, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_combat_unit_food_march_value" },
        { 0x006158C3, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_transport_gold_march_limit" },
        { 0x006158D9, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_transport_gold_march_value" },
        { 0x00615C6B, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_transport_gold_refresh_limit" },
        { 0x00615C7F, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_transport_gold_refresh_value" },
        { 0x005F086C, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_transport_gold_ai_limit" },
        { 0x005F087A, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_transport_gold_ai_value" },
        { 0x005F1E60, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_transport_gold_ai_refresh_limit" },
        { 0x005F1E6A, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "high_transport_gold_ai_refresh_value" },
        { 0x00615937, { 0x20, 0xA1, 0x07, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "high_transport_food_march_limit" },
        { 0x0061594D, { 0x20, 0xA1, 0x07, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "high_transport_food_march_value" },
        { 0x00615D67, { 0x20, 0xA1, 0x07, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "high_transport_food_refresh_limit" },
        { 0x00615D7B, { 0x20, 0xA1, 0x07, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "high_transport_food_refresh_value" },
        { 0x005F084F, { 0x20, 0xA1, 0x07, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "high_transport_food_ai_limit" },
        { 0x005F085F, { 0x20, 0xA1, 0x07, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "high_transport_food_ai_value" },
        { 0x005F1E3D, { 0x20, 0xA1, 0x07, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "high_transport_food_ai_refresh_limit" },
        { 0x005F1E44, { 0x20, 0xA1, 0x07, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "high_transport_food_ai_refresh_value" },
        { 0x00486DDD, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "get_high_city_gold_limit" },
        { 0x00486F4D, { 0x40, 0x42, 0x0F, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "get_high_city_food_limit" },
        { 0x004C13FC, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "report_high_city_gold_limit" },
        { 0x004C140E, { 0x40, 0x42, 0x0F, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "report_high_city_food_limit" },
        { 0x005CA4C6, { 0x40, 0x42, 0x0F, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "allow_high_city_food_awards" },
        { 0x005CAB64, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "recognize_high_city_gold_limit" },
        { 0x005CAB6D, { 0x40, 0x42, 0x0F, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "recognize_high_city_food_limit" },
        { 0x004B7560, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "preserve_high_city_gold" },
        { 0x004B7568, { 0xA0, 0x86, 0x01, 0x00 }, { 0x3F, 0x42, 0x0F, 0x00 }, 4,
          "restore_high_city_gold" },
        { 0x004B758D, { 0x40, 0x42, 0x0F, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "preserve_high_city_food" },
        { 0x004B7595, { 0x40, 0x42, 0x0F, 0x00 }, { 0x7F, 0x96, 0x98, 0x00 }, 4,
          "restore_high_city_food" },
    };
    SetRelativeJump(&patches[0], &GetUnitGoldLimit);
    SetRelativeJump(&patches[1], &GetUnitFoodLimit);
    SetRelativeJump(&patches[2], &SetUnitGold);
    SetRelativeJump(&patches[3], &SetUnitFood);
    SetRelativeJump(&patches[4], &ValidateUnitResources);
    SetRelativeJump(&patches[5], &SetCityGold);
    SetRelativeJump(&patches[6], &SetCityFood);
    SetRelativeJump(&patches[7], &AddCityGold);
    SetRelativeJump(&patches[8], &AddCityFood);
    return host->ApplyPatches("Expanded Resource Limits", patches,
        sizeof(patches) / sizeof(patches[0]));
}
