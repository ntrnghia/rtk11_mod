# Expanded Melee Tactics

Lets spear, pike, and cavalry units share all nine of their vanilla tactics:

- Spear: Thrust, Rush, and Assault
- Pike: Rake, Sideswipe, and Whirlwind
- Cavalry: Onslaught, Breach, and Stampede

## Behavior

The battle menu dynamically lists tactics from all three groups according to the unit's aptitude for each corresponding weapon family:

- Spear aptitude controls the three spear tactics.
- Pike aptitude controls the three pike tactics.
- Cavalry aptitude controls the three cavalry tactics.
- Within each family, B unlocks its B-tier tactic, A also unlocks its A-tier tactic, and S unlocks all three. C unlocks none.

For example, a unit with A spear, S pike, and S cavalry displays two spear tactics, three pike tactics, and three cavalry tactics, for eight total.

Each selection uses the original tactic ID and therefore retains its vanilla Will cost, targeting rules, critical-hit handling, damage pipeline, animation, movement or displacement, and secondary effects. Tactic availability and success calculations use the aptitude of that tactic's original weapon family. For example, Whirlwind checks pike aptitude and still attacks all adjacent valid targets even when used by a spear or cavalry unit.

The acting unit retains the normal properties of its equipped weapon for technologies, skills, and weapon-type damage relationships. The mod applies to player and AI units. Bow, siege, and naval tactic availability remains unchanged, and save data is not edited.

Vanilla reserves only five physical battle-menu slots for tactics. When more than five are unlocked, the mod supplies additional dynamic menu entries and routes each one back to its original vanilla command. All vanilla strategy entries remain present in their original order and retain their enabled or disabled state and explanatory text.

## Compatibility

Built for the verified Steam `San11WPK` executable documented in the parent [README](../README.md). No SIRE installation or configuration is required.

## Enable or disable

The mod is enabled when this file exists:

```text
rtk11_mod\ExpandedMeleeTactics\ExpandedMeleeTactics.dll
```

Remove or rename only that DLL while the game is not running to disable the mod.
