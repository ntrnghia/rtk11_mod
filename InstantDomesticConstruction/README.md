# Instant Domestic Construction

Makes domestic facilities display `0D` and complete immediately when the Develop command executes, for both the player and AI.

## Install

Keep `InstantDomesticConstruction.dll` at:

```text
rtk11_mod\InstantDomesticConstruction\InstantDomesticConstruction.dll
```

The root GameTweaks `d3d9.dll` host loads it automatically. Remove or rename only this plugin DLL to disable the mod.

## How it works

The plugin applies three targeted changes:

1. `0x005BB2E0`: makes the domestic-duration estimator return zero.
2. `0x005BB797`: supplies enough construction progress to reach maximum HP while retaining the game's normal durability cap.
3. `0x005B93D8`: finalizes the Develop command normally, resolves the facility from its selected map cell, and invokes the game's scheduled facility-order dispatcher immediately.

This preserves normal completion bookkeeping, including construction state, officer release, city effects, and notifications.

Military facilities built by map units use a separate system and are not affected.
