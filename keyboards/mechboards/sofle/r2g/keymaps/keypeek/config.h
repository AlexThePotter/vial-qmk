/* SPDX-License-Identifier: GPL-2.0-or-later */

#pragma once

#define VIAL_KEYBOARD_UID {0x95, 0xEB, 0xF9, 0x9C, 0x56, 0x05, 0x46, 0x82}

#define VIAL_UNLOCK_COMBO_ROWS {0, 0}
#define VIAL_UNLOCK_COMBO_COLS {0, 1}

/* Mechboards' vial-qmk fork predates raw_hid_receive_user, so the keypeek
 * module's own Vial handler can't chain. keymap.c routes commands instead. */
#define KEYPEEK_DISABLE_RAW_HID_HANDLER
