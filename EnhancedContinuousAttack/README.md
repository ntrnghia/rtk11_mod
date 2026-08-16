# Enhanced Continuous Attack

Changes the vanilla **Continuous Attack (CAttack)** skill from a 50% chance to repeat a normal attack into a guaranteed repeat for both normal attacks and tactics.

## Behavior

- Normal attacks activate Continuous Attack at 100% probability.
- Tactics also activate Continuous Attack at 100% probability.
- A repeated tactic uses the same tactic as the first attack.
- A repeated tactic does not consume Will a second time.
- Each tactic activation performs its own normal success, critical-hit, damage, displacement, and secondary-effect calculations.
- A tactic does not repeat if its first activation destroys the target or starts a duel.
- Applies to player and AI units that possess Continuous Attack.
- Does not alter units without Continuous Attack.
- Does not edit save data.

All other vanilla combat rules remain unchanged.

## Compatibility

Built for the verified Steam `San11WPK` executable documented in the parent [README](../README.md). No SIRE installation or configuration is required.

## Enable or disable

The mod is enabled when this file exists:

```text
rtk11_mod\EnhancedContinuousAttack\EnhancedContinuousAttack.dll
```

Remove or rename only that DLL while the game is not running to disable the mod.
