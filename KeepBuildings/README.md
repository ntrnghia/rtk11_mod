# Keep Buildings

Preserves completed domestic facilities when an enemy city is captured in **RTK11 PUK**.

## Install

Keep `KeepBuildings.dll` at:

```text
rtk11_mod\KeepBuildings\KeepBuildings.dll
```

The root GameTweaks `d3d9.dll` host loads it automatically. Remove or rename only this plugin DLL to disable the mod.

## How it works

The city-capture routine collects the city's completed facilities and calculates how many should be destroyed. Its original conditional branch at `0x004B356C` skips the destruction loop only when that count is zero.

The plugin changes the branch from `JLE` (`0x7E`) to an unconditional `JMP` (`0xEB`), always skipping only the capture-specific destruction loop at `0x004B3570–0x004B3585`.

Other map-object destruction and ownership systems are not modified.
