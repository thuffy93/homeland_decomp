#ifndef GAME_MAIN_PAD_H
#define GAME_MAIN_PAD_H

// The controllers as main.dol's own code sees them (unk_80021900 and
// neighbours). The REL code's copy of these helpers is in
// include/game/StateCCP.h; the address names are kept for it.

// Controller button state (0x28 bytes per port).
struct PadStatus {
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ u32 mButtons;
    /* 0x14 */ u8 unk14[0x14];
};

// A player's controller.
struct PlayerPad {
    /* 0x0 */ u8 mPort;
    /* 0x1 */ u8 unk1[7];
};

extern "C" {
extern PadStatus lbl_8030A138[];
u8 fn_80022DE0(PlayerPad* pad); // pad usable
void fn_80029D18(int sound);    // plays a system sound
}

inline u8 PadCancelHeld(PlayerPad* pad) {
    return fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mButtons >> 9) & 1 : 0;
}

inline u8 PadConfirmHeld(PlayerPad* pad) {
    return fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mButtons >> 8) & 1 : 0;
}

// Whether any of the buttons in mask is held.
inline u8 PadButtonsHeld(PlayerPad* pad, u32 mask) {
    return fn_80022DE0(pad) ? (mask & lbl_8030A138[pad->mPort].mButtons) != 0 : 0;
}

#endif
