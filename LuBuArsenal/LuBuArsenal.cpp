// Make Lu Bu pass every vanilla skill-ownership query for skill IDs 0-99.

#include <string.h>
#include "../PluginApi.h"

typedef int (__thiscall *HasSkill_t)(void*, int);

static int __fastcall HasSkillHook(void* person, void*, int skillId) {
    if (person && (unsigned int)skillId < 100) {
        const char* name = (const char*)person + 0x04;
        if (name[0] == 'L' && name[1] == 'u' && name[2] == 0 &&
            name[5] == 'B' && name[6] == 'u' && name[7] == 0)
            return 1;
    }
    return ((HasSkill_t)0x004890F0)(person, skillId);
}

extern "C" BOOL __cdecl GameTweaks_Initialize(const GameTweaksHost* host) {
    if (!host || host->size != sizeof(GameTweaksHost) ||
        host->version != GAMETWEAKS_API_VERSION)
        return FALSE;

    IMAGE_SECTION_HEADER* sections = IMAGE_FIRST_SECTION(host->ntHeaders);
    IMAGE_SECTION_HEADER* text = NULL;
    for (WORD i = 0; i < host->ntHeaders->FileHeader.NumberOfSections; ++i) {
        if (memcmp(sections[i].Name, ".text", 5) == 0) {
            text = sections + i;
            break;
        }
    }
    if (!text) {
        host->Log("ERROR: Lu Bu Arsenal could not find the executable code section.\n");
        return FALSE;
    }

    GameTweaksPatch patches[53] = {};
    SIZE_T count = 0;
    BYTE* code = (BYTE*)host->executable + text->VirtualAddress;
    for (SIZE_T i = 0; i + 5 <= text->Misc.VirtualSize; ++i) {
        if (code[i] != 0xE8) continue;
        LONG relative;
        memcpy(&relative, code + i + 1, sizeof(relative));
        DWORD call = (DWORD)(code + i);
        if (call + 5 + relative != 0x004890F0) continue;
        if (count == sizeof(patches) / sizeof(patches[0])) {
            host->Log("ERROR: Lu Bu Arsenal found too many HasSkill callers.\n");
            return FALSE;
        }
        patches[count].address = call + 1;
        patches[count].length = sizeof(relative);
        memcpy(patches[count].expected, code + i + 1, sizeof(relative));
        relative = (LONG)((DWORD)&HasSkillHook - (call + 5));
        memcpy(patches[count].replacement, &relative, sizeof(relative));
        ++count;
    }
    if (count != sizeof(patches) / sizeof(patches[0])) {
        host->Log("ERROR: Lu Bu Arsenal found %u of 53 HasSkill callers.\n",
            (unsigned int)count);
        return FALSE;
    }
    if (!host->ApplyPatches("Lu Bu Arsenal", patches, count)) return FALSE;
    host->Log("Lu Bu Arsenal: routed %u HasSkill callers.\n", (unsigned int)count);
    return TRUE;
}
