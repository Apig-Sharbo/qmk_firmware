# In the project's root directory run the following:
```shell
qmk compile -kb dztech/dz60rgb/v2 -km apig-sharbo
```
# To flash the keyboard (Linux):
Put the board into boot mode (see below), then run from the project root:
```shell
qmk flash -kb dztech/dz60rgb/v2 -km apig-sharbo
```
This erases, writes, and resets the board via the LUFA DFU bootloader. If the board is not detected, enter boot mode manually and retry.

# Clearing EEPROM and entering boot mode (key sequence):
Both actions are on layer 2, reached by holding `MO(1)` (bottom row, between right Ctrl and Left arrow) and tapping `MO(2)` (comma key on layer 1).

1. **Clear EEPROM:** while holding the layer-2 access, press the **right Enter** key position (`EE_CLR`). This wipes the whole EEPROM; win-mode/SOCD settings reset to defaults (Mac mode, SOCD off).
2. **Enter boot mode:** press the **right backslash** key position (`QK_BOOT`). The board reboots into the DFU bootloader (RGB typically goes dark).

Hardware fallback if `QK_BOOT` doesn't trigger: short the **RST** and **GND** pads on the Pro Micro footprint to force DFU mode.

# To generate keymap.json, run the following from root:
```shell
qmk c2json -kb dztech/dz60rgb/v2 -km apig-sharbo -o keyboards/dztech/dz60rgb/keymaps/apig-sharbo/apig-sharbo-keymap.json keyboards/dztech/dz60rgb/keymaps/apig-sharbo/keymap.c
```

# Viewing/editing in the QMK Configurator:
Open [https://config.qmk.fm/#/dztech/dz60rgb/v2/LAYOUT](https://config.qmk.fm/#/dztech/dz60rgb/v2/LAYOUT) (keyboard and layout are preselected), click the **cloud-upload icon** ("import from URL", bottom toolbar), paste this URL, and click **Load**:

```
https://raw.githubusercontent.com/Apig-Sharbo/qmk_firmware/upgrade-0.35.2/keyboards/dztech/dz60rgb/keymaps/apig-sharbo/apig-sharbo-keymap.json
```

The repo must stay public and the URL must be served with CORS headers — raw.githubusercontent.com does both.

Alternative without a URL: the plain **upload icon** loads the local file `keyboards/dztech/dz60rgb/keymaps/apig-sharbo/apig-sharbo-keymap.json`.

The URL serves the JSON committed to the `upgrade-0.35.2` branch, so after changing `keymap.c`, regenerate, commit, and push before the configurator sees the change:
```shell
qmk c2json -kb dztech/dz60rgb/v2 -km apig-sharbo -o keyboards/dztech/dz60rgb/keymaps/apig-sharbo/apig-sharbo-keymap.json keyboards/dztech/dz60rgb/keymaps/apig-sharbo/keymap.c && git add keyboards/dztech/dz60rgb/keymaps/apig-sharbo/apig-sharbo-keymap.json && git commit -m "chore(keymap): regenerate configurator json" && git push
```

Notes:
- The configurator has no deep link that auto-loads a keymap JSON, so the URL import is one paste + Load.
- Custom keycodes (`TG_MACWIN`, `SOCDTOG`) are unknown to the configurator and will display as unrecognized. Treat it as a viewer/editor for standard layers; compile from this repo for real firmware.
- If you rename/delete the `upgrade-0.35.2` branch or merge it into another one, update the branch name in the URL above.
