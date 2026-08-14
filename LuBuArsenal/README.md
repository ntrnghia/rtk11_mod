# Lu Bu Arsenal

Gives Lu Bu **all 100 skills** in Romance of the Three Kingdoms XI PUK via a `d3d9.dll` proxy that hooks the game's `HasSkill` function. No game files are modified — just drop the DLL in the game folder.

## Install

Copy `d3d9.dll` into the game folder (`San11WPK/`), next to `san11pk.exe`.

## Uninstall

Delete `d3d9.dll` from the game folder.

## How it works

The game stores one skill per officer. A centralized function at `0x004890F0` checks whether an officer has a given skill:

```c
bool __thiscall HasSkill(Person* this, int skillId)  // at 0x004890F0
```

It is called 53 times throughout the game. Our DLL patches the first 6 bytes with a `JMP` to a replacement function that:

1. Checks if the person is Lu Bu (by name at struct offset `+0x04`)
2. If Lu Bu → returns `true` for any skill ID 0–99
3. Otherwise → original behavior (exact skill match)

### Person struct (in-memory, 400 bytes)

| Offset | Field |
|--------|-------|
| `+0x00` | vtable pointer (4 bytes) |
| `+0x04` | Surname (5 bytes, null-padded ASCII) |
| `+0x09` | Given name (5 bytes) |
| `+0xC8` | Stats: LEA, WAR, INT, POL, CHR (1 byte each) |
| `+0xE8` | Skill (int32, only low byte used) |

### Reverse engineering path

1. Found `PsIsSkillOn` string in the exe → script function name table
2. Memory scanner found the Person struct in a mapped file-data region
3. Confirmed the game reads the skill byte directly from mapped scenario data (modified Lu Bu's skill to Gladden → effect appeared immediately)
4. Hardware breakpoint (DR0, data read/write) caught the read instruction: `mov esi, [esi+0xE8]` at `0x004CA4F3`
5. Traced to `HasSkill` at `0x004890F0` — simple `thiscall` comparing `person->skill == skillId`
6. Identified Lu Bu by name (not skill value) because 251 officers share skill 0 (empty slots)

## Build

Requires Visual Studio 2022 Build Tools (x86 C++ toolchain).

```bat
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars32.bat"
cl /nologo /O2 /EHsc /LD d3d9.cpp /Fe:d3d9.dll /link /DEF:d3d9.def psapi.lib user32.lib
```

## Files

| File | Description |
|------|-------------|
| `d3d9.cpp` | Proxy DLL source — hooks `HasSkill` |
| `d3d9.def` | DLL exports (`Direct3DCreate9 @16`) |
| `d3d9.dll` | Built proxy DLL (x86) |

## Game info

- **Game:** Romance of the Three Kingdoms XI PUK (Steam)
- **Exe:** `san11pk.exe` (159 MB, PE32 x86, image base `0x00400000`)
- **Proxy target:** `d3d9.dll` (game imports only `Direct3DCreate9`)
