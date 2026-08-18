# One AP Rewards

Reduces the player **Reward** command's action-point cost from **5 AP to 1 AP per selected officer**. Reward is available with 1 AP, the interface reports the new per-person cost, and a batch of officers costs exactly its officer count in AP.

All other Reward behavior remains unchanged, including its gold cost and loyalty effect. This mod does not change periodic loyalty loss or any other command's AP cost.

Disable SIRE's **Edit AP Cost** (`AdminCost`) option while this plugin is active because both modify Reward's AP calculations.

## Enable or disable

The mod is enabled when this file is present:

```text
rtk11_mod\OneAPRewards\OneAPRewards.dll
```

Remove or rename the DLL before launching the game to disable only this mod.
