// Share spear, pike, and cavalry tactics according to each corresponding aptitude.

#include <string.h>
#include "../PluginApi.h"

struct ExpandedMenuState {
    BYTE* menu;
    int tacticCount;
    int tacticIds[9];
    int tacticStates[9];
    char tacticText[9][128];
    int strategyCount;
    int strategyIds[9];
    int strategyStates[9];
    char strategyText[9][128];
    int originalStrategyCount;
    int originalStrategyIds[10];
    int originalStrategyStates[10];
    bool active;
};

static ExpandedMenuState g_menu = {};

static int& ItemState(BYTE* menu, int slot) {
    return *reinterpret_cast<int*>(menu + 0x35C + slot * sizeof(int));
}

static BYTE* ItemWidget(BYTE* menu, int slot) {
    return menu + 0x3BC + slot * 0x8C;
}

static int __fastcall IsExpandedMeleeTacticAvailable(
    const void* equipment, void*, int tacticId) {
    if ((equipment == reinterpret_cast<const void*>(0x0727EA4C) ||
         equipment == reinterpret_cast<const void*>(0x0727EAEC) ||
         equipment == reinterpret_cast<const void*>(0x0727EC2C)) &&
        ((tacticId >= 0 && tacticId <= 5) || (tacticId >= 9 && tacticId <= 11)))
        return 1;
    return reinterpret_cast<int (__thiscall*)(const void*, int)>(0x0047EE30)(
        equipment, tacticId);
}

static __declspec(naked) void GetTacticFamilyAptitude() {
    __asm {
        cmp ebx, 3
        jl spear
        cmp ebx, 6
        jl pike
        cmp ebx, 9
        jl original
        cmp ebx, 0Bh
        jle cavalry
    original:
        mov eax, 00496D50h
        jmp eax
    spear:
        mov dword ptr [esp + 4], 1
        jmp original
    pike:
        mov dword ptr [esp + 4], 2
        jmp original
    cavalry:
        mov dword ptr [esp + 4], 4
        jmp original
    }
}

static __declspec(naked) void GetTacticFamilySuccessAptitude() {
    __asm {
        cmp ebp, 3
        jl spear
        cmp ebp, 6
        jl pike
        cmp ebp, 9
        jl original
        cmp ebp, 0Bh
        jle cavalry
    original:
        mov eax, 00496D70h
        jmp eax
    spear:
        mov edx, 1
        jmp family
    pike:
        mov edx, 2
        jmp family
    cavalry:
        mov edx, 4
    family:
        push edx
        mov eax, 00496D50h
        call eax
        ret
    }
}

static void __cdecl CaptureStrategies(BYTE* menu) {
    g_menu.menu = menu;
    g_menu.active = false;
    g_menu.strategyCount = 0;
    g_menu.originalStrategyCount = *reinterpret_cast<int*>(menu + 0x10F0);
    memcpy(g_menu.originalStrategyIds, menu + 0x10F4,
        sizeof(g_menu.originalStrategyIds));
    memcpy(g_menu.originalStrategyStates, menu + 0x111C,
        sizeof(g_menu.originalStrategyStates));

    int visibleCount = *reinterpret_cast<int*>(menu + 0x1144);
    if (visibleCount < 0) visibleCount = 0;
    if (visibleCount > 9) visibleCount = 9;
    for (int strategyId = 0; strategyId < visibleCount; ++strategyId) {
        int state = ItemState(menu, 15 + strategyId);
        g_menu.strategyIds[g_menu.strategyCount] = strategyId;
        g_menu.strategyStates[g_menu.strategyCount] = state;
        const char* text = *reinterpret_cast<const char**>(
            ItemWidget(menu, 15 + strategyId));
        strncpy_s(g_menu.strategyText[g_menu.strategyCount],
            sizeof(g_menu.strategyText[g_menu.strategyCount]), text ? text : "", _TRUNCATE);
        ++g_menu.strategyCount;
    }
}

static __declspec(naked) void BuildTacticAvailability() {
    __asm {
        pushad
        push esi
        call CaptureStrategies
        add esp, 4
        popad
        mov eax, 005A3A60h
        jmp eax
    }
}

static void __fastcall FinalizeExpandedMenu(BYTE* menu, void*) {
    int tacticCount = *reinterpret_cast<int*>(menu + 0x10DC);
    g_menu.active = menu == g_menu.menu && tacticCount > 5;
    if (g_menu.active) {
        if (tacticCount > 9) tacticCount = 9;
        g_menu.tacticCount = tacticCount;
        for (int i = 0; i < tacticCount; ++i) {
            g_menu.tacticIds[i] = *reinterpret_cast<int*>(menu + 0x10E0 + i * sizeof(int));
            g_menu.tacticStates[i] = ItemState(menu, 10 + i);
            const char* text = *reinterpret_cast<const char**>(ItemWidget(menu, 10 + i));
            strncpy_s(g_menu.tacticText[i], sizeof(g_menu.tacticText[i]),
                text ? text : "", _TRUNCATE);
        }

        *reinterpret_cast<int*>(menu + 0x10F0) = g_menu.originalStrategyCount;
        memcpy(menu + 0x10F4, g_menu.originalStrategyIds,
            sizeof(g_menu.originalStrategyIds));
        memcpy(menu + 0x111C, g_menu.originalStrategyStates,
            sizeof(g_menu.originalStrategyStates));
    }
    reinterpret_cast<void (__thiscall*)(void*)>(0x006173D0)(menu);
}

static int __fastcall GetDynamicItemRange(
    BYTE* menu, void*, int group, int* first, int* last) {
    if (g_menu.active && menu == g_menu.menu) {
        if (group == 3) {
            *first = 10;
            *last = 9 + g_menu.tacticCount;
            return 1;
        }
        if (group == 5) {
            *first = 10 + g_menu.tacticCount;
            *last = *first + g_menu.strategyCount - 1;
            return 1;
        }
    }
    return reinterpret_cast<int (__thiscall*)(void*, int, int*, int*)>(0x005779C0)(
        menu, group, first, last);
}

static int __fastcall GetDynamicItemState(BYTE* menu, void*, int slot) {
    if (g_menu.active && menu == g_menu.menu) {
        int index = slot - 10;
        if (index >= 0 && index < g_menu.tacticCount)
            return g_menu.tacticStates[index];
        index -= g_menu.tacticCount;
        if (index >= 0 && index < g_menu.strategyCount)
            return g_menu.strategyStates[index];
    }
    return reinterpret_cast<int (__thiscall*)(void*, int)>(0x00577A30)(menu, slot);
}

static const char* __fastcall GetDynamicItemText(BYTE* menu, void*, int slot) {
    if (g_menu.active && menu == g_menu.menu) {
        int index = slot - 10;
        if (index >= 0 && index < g_menu.tacticCount)
            return g_menu.tacticText[index];
        index -= g_menu.tacticCount;
        if (index >= 0 && index < g_menu.strategyCount)
            return g_menu.strategyText[index];
    }
    return reinterpret_cast<const char* (__thiscall*)(void*, int)>(0x00578620)(menu, slot);
}

static const char* __fastcall GetDynamicItemDescription(BYTE* menu, void*, int slot) {
    if (g_menu.active && menu == g_menu.menu) {
        int index = slot - 10;
        if (index >= 0 && index < g_menu.tacticCount)
            return reinterpret_cast<const char* (__cdecl*)(int, void*)>(0x00577800)(
                g_menu.tacticIds[index], *reinterpret_cast<void**>(menu + 0x354));
        index -= g_menu.tacticCount;
        if (index >= 0 && index < g_menu.strategyCount)
            return reinterpret_cast<const char* (__cdecl*)(int, void*)>(0x005777C0)(
                g_menu.strategyIds[index], *reinterpret_cast<void**>(menu + 0x354));
    }
    return reinterpret_cast<const char* (__thiscall*)(void*, int)>(0x00578530)(menu, slot);
}

static int __fastcall GetDynamicItemIcon(BYTE* menu, void*, int slot) {
    if (g_menu.active && menu == g_menu.menu) {
        int index = slot - 10;
        if (index >= 0 && index < g_menu.tacticCount)
            return *reinterpret_cast<int*>(0x0084A170 + g_menu.tacticIds[index] * sizeof(int));
        index -= g_menu.tacticCount;
        if (index >= 0 && index < g_menu.strategyCount)
            return reinterpret_cast<int (__thiscall*)(void*, int)>(0x00577A70)(
                menu, 15 + g_menu.strategyIds[index]);
    }
    return reinterpret_cast<int (__thiscall*)(void*, int)>(0x00577A70)(menu, slot);
}

static int __fastcall SelectDynamicMenuItem(BYTE* menu, void*, int x, int y) {
    int slot = reinterpret_cast<int (__thiscall*)(void*, int, int)>(0x00617F00)(menu, x, y);
    if (g_menu.active && menu == g_menu.menu) {
        int index = slot - 10;
        if (index >= 0 && index < g_menu.tacticCount) {
            *reinterpret_cast<int*>(menu + 0x10E0) = g_menu.tacticIds[index];
            return 10;
        }
        index -= g_menu.tacticCount;
        if (index >= 0 && index < g_menu.strategyCount)
            return 15 + g_menu.strategyIds[index];
    }
    return slot;
}

static void SetRelativeCall(GameTweaksPatch* patch, const void* target) {
    DWORD relative = (DWORD)target - (patch->address + 5);
    patch->replacement[0] = 0xE8;
    memcpy(patch->replacement + 1, &relative, sizeof(relative));
}

static void SetAddress(GameTweaksPatch* patch, const void* target) {
    memcpy(patch->replacement, &target, sizeof(target));
}

extern "C" BOOL __cdecl GameTweaks_Initialize(const GameTweaksHost* host) {
    if (!host || host->size != sizeof(GameTweaksHost) ||
        host->version != GAMETWEAKS_API_VERSION)
        return FALSE;

    GameTweaksPatch patches[] = {
        { 0x005A3AD5,
          { 0xE8, 0x56, 0xB3, 0xED, 0xFF },
          { 0xE8 },
          5, "share_melee_tactics" },
        { 0x005A3AF9,
          { 0xE8, 0x52, 0x32, 0xEF, 0xFF },
          { 0xE8 },
          5, "use_tactic_family_aptitude" },
        { 0x005AF877,
          { 0xE8, 0xB4, 0xF5, 0xEC, 0xFF },
          { 0xE8 },
          5, "allow_shared_melee_tactics" },
        { 0x005AF8E6,
          { 0xE8, 0x85, 0x74, 0xEE, 0xFF },
          { 0xE8 },
          5, "use_tactic_family_success_aptitude" },
        { 0x005781D9,
          { 0xE8, 0x82, 0xB8, 0x02, 0x00 },
          { 0xE8 },
          5, "capture_strategy_menu_entries" },
        { 0x0057848E,
          { 0xE8, 0x3D, 0xEF, 0x09, 0x00 },
          { 0xE8 },
          5, "rebuild_dynamic_battle_menu" },
        { 0x005797B5,
          { 0xE8, 0x46, 0xE7, 0x09, 0x00 },
          { 0xE8 },
          5, "route_dynamic_battle_selection" },
        { 0x0084A128,
          { 0xC0, 0x79, 0x57, 0x00 },
          {},
          4, "resize_dynamic_battle_groups" },
        { 0x0084A134,
          { 0x30, 0x85, 0x57, 0x00 },
          {},
          4, "describe_dynamic_battle_entries" },
        { 0x0084A13C,
          { 0x30, 0x7A, 0x57, 0x00 },
          {},
          4, "state_for_dynamic_battle_entries" },
        { 0x0084A140,
          { 0x70, 0x7A, 0x57, 0x00 },
          {},
          4, "icon_for_dynamic_battle_entries" },
        { 0x0084A144,
          { 0x20, 0x86, 0x57, 0x00 },
          {},
          4, "text_for_dynamic_battle_entries" },
    };
    SetRelativeCall(&patches[0], &IsExpandedMeleeTacticAvailable);
    SetRelativeCall(&patches[1], &GetTacticFamilyAptitude);
    SetRelativeCall(&patches[2], &IsExpandedMeleeTacticAvailable);
    SetRelativeCall(&patches[3], &GetTacticFamilySuccessAptitude);
    SetRelativeCall(&patches[4], &BuildTacticAvailability);
    SetRelativeCall(&patches[5], &FinalizeExpandedMenu);
    SetRelativeCall(&patches[6], &SelectDynamicMenuItem);
    SetAddress(&patches[7], &GetDynamicItemRange);
    SetAddress(&patches[8], &GetDynamicItemDescription);
    SetAddress(&patches[9], &GetDynamicItemState);
    SetAddress(&patches[10], &GetDynamicItemIcon);
    SetAddress(&patches[11], &GetDynamicItemText);
    return host->ApplyPatches("Expanded Melee Tactics", patches,
        sizeof(patches) / sizeof(patches[0]));
}
