#ifndef GAMETWEAKS_PLUGIN_API_H
#define GAMETWEAKS_PLUGIN_API_H

#include <windows.h>

#define GAMETWEAKS_API_VERSION 1
#define GAMETWEAKS_MAX_PATCH_LENGTH 5

struct GameTweaksPatch {
    DWORD address;
    BYTE expected[GAMETWEAKS_MAX_PATCH_LENGTH];
    BYTE replacement[GAMETWEAKS_MAX_PATCH_LENGTH];
    SIZE_T length;
    const char* description;
};

struct GameTweaksHost {
    DWORD size;
    DWORD version;
    HMODULE executable;
    IMAGE_NT_HEADERS32* ntHeaders;
    bool (__cdecl *ApplyPatches)(const char*, const GameTweaksPatch*, SIZE_T);
    void (__cdecl *Log)(const char*, ...);
};

typedef BOOL (__cdecl *GameTweaksInitialize_t)(const GameTweaksHost*);

#endif
