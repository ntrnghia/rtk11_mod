# Instant Domestic Construction

Makes domestic construction, facility upgrades, outfitting, and Research display `0D` and complete immediately for both the player and AI.

`Research` here means the force Technique Research command. The separate `R&D Ability` command is not affected.

## Install

Keep `InstantDomesticConstruction.dll` at:

```text
rtk11_mod\InstantDomesticConstruction\InstantDomesticConstruction.dll
```

The root GameTweaks `d3d9.dll` host loads it automatically. Remove or rename only this plugin DLL to disable the mod.

## How it works

The plugin applies ten targeted changes:

1. `0x005BB2E0`: makes the domestic-construction duration estimator return zero.
2. `0x005BB797`: supplies enough construction progress to reach maximum HP while retaining the game's normal durability cap.
3. `0x005B93D8`: finalizes Develop normally and immediately dispatches its completed facility order.
4. `0x0057D463`: displays zero turns in Upgrade's command UI.
5. `0x0060F10A`: displays zero days in Upgrade's description.
6. `0x005B9A48`: fills the new facility to its normal durability cap, invokes Upgrade's vanilla completion handler, finalizes the command normally, and releases its officer.
7. `0x005C6CA0`: makes the shared Outfit duration estimator return zero in both the command UI and execution path.
8. `0x005B9438`: finalizes Outfit normally, invokes the vanilla completion handler immediately for siege engines and ships, and releases all assigned officers.
9. `0x005D7DD0`: makes the shared Research duration estimator return zero in the command UI and execution path.
10. `0x005B94C8`: finalizes Research normally, immediately invokes its vanilla Technique completion handler, and releases all assigned officers.

The completion hooks retain vanilla city effects, equipment and Technique delivery, experience, merit, technique points, notifications, and command costs while clearing officer tasks, action state, and stay timers.

Military facilities built by map units use a separate system and are not affected.
