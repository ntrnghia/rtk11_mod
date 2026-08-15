# Auto-Save Slot — Documentation Only

This mod is not implemented and has no active DLL.

## Discovery

RTK11 PUK already calls its save routine after advancing the day:

```text
save_game(buffer, 0)
```

Slot `0` writes `Save000.s11`, which is hidden from the normal load menu. Visible slots are `1–32` (`Save001.s11` through `Save032.s11`).

## Possible implementation

A future plugin could intercept the game's existing call to `save_game` and change only an actual auto-save request from slot `0` to slot `1`:

```cpp
if (slot == 0) slot = 1;
```

Known details:

- `save_game`: `0x0043AAD0`, `__stdcall`, `ret 8`
- Save path format: `SaveData\\Save%03d.s11` at `0x007924B0`
- RNG seed: `0x008A5D44`
- Game state object: `0x06ED3778`

The same routine is also called for slots `1–32` when reading save metadata. Any implementation must distinguish the normal metadata calls and preserve them.

Calling `save_game` directly during day-advance processing previously caused crashes. A future implementation should intercept the game's correctly timed call rather than initiating a new save.
