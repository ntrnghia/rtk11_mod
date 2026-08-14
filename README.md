# RTK11 PUK Mods

Mods for **Romance of the Three Kingdoms XI PUK** (Steam, `San11WPK`).

Each mod is a drop-in DLL — no game files are modified. Remove the DLL to uninstall.

## Mods

### [Lu Bu Arsenal](LuBuArsenal/)

Gives Lu Bu all 100 skills by hooking the game's centralized `HasSkill` function via a `d3d9.dll` proxy.

## How the DLL proxy works

The game executable (`san11pk.exe`, PE32 x86) imports `d3d9.dll` with a single function: `Direct3DCreate9`. Our proxy DLL forwards that call to the real system `d3d9.dll` while running mod code in a background thread. This is the same technique used in [HoMM 3 `version.dll` mods](https://github.com/ntrnghia/homm3_mod).

## Build

All mods require Visual Studio 2022 Build Tools with the x86 C++ toolchain (`vcvars32.bat`).
