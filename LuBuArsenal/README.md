# Lu Bu Arsenal

Makes Lu Bu pass every vanilla skill-ownership query for skill IDs `0–99` in **RTK11 PUK**.

## Install

Keep `LuBuArsenal.dll` at:

```text
rtk11_mod\LuBuArsenal\LuBuArsenal.dll
```

The root GameTweaks `d3d9.dll` host loads it automatically. Remove or rename only this plugin DLL to disable the mod.

## How it works

The vanilla game stores one primary skill per officer and checks ownership through `HasSkill` at `0x004890F0`. The plugin finds all 53 direct vanilla callers and rewrites their relative call operands to route requests through a Lu Bu check. The original `HasSkill` function itself remains untouched.

For Lu Bu and a valid vanilla ID, the hook returns full 32-bit `EAX = 1`. Every other officer or out-of-range request delegates to the original game function.

## Scope

Lu Bu virtually owns all 100 vanilla skills for gameplay systems using the official ownership query. His stored and displayed primary skill remains `FlyGen`, and save data is not changed.

Interfaces, sorting, or AI logic that directly read the single primary-skill field can therefore still see only `FlyGen`. Contextual skill effects also retain their normal weapon, unit, city, relationship, terrain, command, stat, and timing requirements.
