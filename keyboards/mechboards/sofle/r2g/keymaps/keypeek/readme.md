# Sofle Pro R2G – Vial + KeyPeek

Mechboards' `vial` keymap for the Sofle Pro R2G with the
[KeyPeek](https://github.com/srwi/keypeek) layer-notify module added, so the
KeyPeek desktop app can show the live layer overlay.

Changes from `keymaps/vial`:

- `keymap.json` enables the `srwi/keypeek_layer_notify` community module
  (`modules/srwi` submodule).
- `rules.mk` sets `RAW_ENABLE = yes`.
- `config.h` defines `KEYPEEK_DISABLE_RAW_HID_HANDLER`: the module's own Vial
  handler chains to `raw_hid_receive_user`, which vial-qmk (upstream included)
  doesn't provide, so it won't build.
- `keymap.c` defines `raw_hid_receive_kb` to pass KeyPeek's commands to the
  module and mark anything else unhandled.

The Vial keyboard UID is unchanged, so the Vial app still recognises the board.

## Build

    git submodule update --init --recursive
    qmk compile -kb mechboards/sofle/r2g -km keypeek

## Flash

Flash both halves. Hold the half's outermost top-row key (or the BOOT button
underneath) while plugging USB into that half, then copy
`mechboards_sofle_r2g_keypeek.uf2` to the `RPI-RP2` drive.

## Note

KeyPeek and Vial both use the raw HID interface. Close KeyPeek while using
Vial (or vial.rocks), or Vial will time out.
