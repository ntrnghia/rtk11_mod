# Expanded Resource Limits

Raises gold and food capacities to high, finite values that remain within the existing UI's practical digit widths:

| Entity | Gold | Food |
|---|---:|---:|
| City | 999,999 | 9,999,999 |
| Combat unit | 99,999 | 999,999 |
| Transport unit | 999,999 | 9,999,999 |

The plugin keeps bounded setters instead of making resources literally unlimited. It updates the game's authoritative city and unit capacity queries, absolute setters, additive city-resource paths, save validation, march and transport ceilings, AI unit-supply ceilings, and the remaining city-specific capacity checks. City additions use 64-bit intermediate arithmetic before clamping.

Normal port and gate capacities are unchanged. Existing Gold/Food capacity options in SIRE must be disabled while this plugin is active because both systems patch the same executable routines.

The patch affects player and AI cities and units. Values beyond the new capacities are clamped rather than allowed to overflow signed 32-bit resource storage.
