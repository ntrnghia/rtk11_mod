# Combined Capture Resources

Capturing a **city, port, or gate** preserves all of the base's existing gold, food, weapons, siege equipment, and vessels. Vanilla capture processing then adds the capturing army's gold, food, and carried equipment. The resulting inventory is therefore:

```text
captured base inventory + capturing army inventory
```

This includes all 12 vanilla equipment types, including Spear, Pike, Bow, Horse, Ram, Tower, and Ship. The normal per-base capacity limits still apply. If a combined amount exceeds its capacity, vanilla clamping discards the excess.

Vanilla normally preserves only `max(5, unit Charisma / 10)%` of every captured-base resource before transferring the capturing army into the base. This mod bypasses that reduction for gold, food, and all equipment and vessel types. Vanilla handling remains unchanged for troops and Will.

The patch affects player and AI captures.

## Enable or disable

The mod is enabled when this file is present:

```text
rtk11_mod\CombinedCaptureResources\CombinedCaptureResources.dll
```

Remove or rename the DLL before launching the game to disable only this mod.
