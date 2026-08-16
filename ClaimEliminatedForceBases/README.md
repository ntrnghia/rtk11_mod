# Claim Eliminated Force Bases

When a force loses its last city, its remaining **ports and gates** transfer to the force that captured the last city and retain their existing:

- Gold
- Food
- Weapons
- Siege equipment
- Vessels

All 12 vanilla equipment types are preserved. Troops, Will, durability, and the rest of vanilla force-elimination processing remain unchanged.

Vanilla normally clears these resources while neutralizing every remaining port and gate of the eliminated force. This mod records the force and district that capture the last city, runs the original neutralization routine, restores the saved inventory through the game's normal bounded setters, and assigns each affected port and gate to that district. Normal per-base capacity limits therefore still apply.

This mod affects only bases neutralized because their force was eliminated. For resources in the city actually captured, or in an ordinarily captured port or gate, use [Combined Capture Resources](../CombinedCaptureResources/).

## Enable or disable

The mod is enabled when this file is present:

```text
rtk11_mod\ClaimEliminatedForceBases\ClaimEliminatedForceBases.dll
```

Remove or rename the DLL before launching the game to disable only this mod.
