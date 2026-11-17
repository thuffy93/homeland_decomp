#ifndef GAME_STATECCP_H
#define GAME_STATECCP_H

#include "types.h"
#include "game/NetMsg.h"
#include "game/CCreature.h"
#include "game/TState.h"

// Controller button state (main.dol 0x8030A138, 0x28 bytes per port).
struct PadStatus {
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ u32 mButtons;
    /* 0x14 */ u8 unk14[0x14];
};

extern "C" {
extern PadStatus lbl_8030A138[];
void fn_80021EEC(int a, struct PlayerPad* pad);  // update the pad (main.dol)
u8 fn_80022DE0(struct PlayerPad* pad);           // pad usable (main.dol)
}

// A player's controller (CControllablePlayer+0x418). Placeholder names.
struct PlayerPad {
    /* 0x0 */ u8 mPort;
    /* 0x1 */ u8 unk1[7];
};

inline u8 PadCancelHeld(PlayerPad* pad) {
    return fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mButtons >> 9) & 1 : 0;
}

inline u8 PadConfirmHeld(PlayerPad* pad) {
    return fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mButtons >> 8) & 1 : 0;
}

inline u8 PadAnyFaceHeld(PlayerPad* pad) {
    return fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mButtons & 0xF) != 0 : 0;
}

// The local player (CControllablePlayer.cpp). Only the fields used so far.
class CControllablePlayer : public CCreature {
public:
    void ReturnToNormal(); // back to StateCCPNormal (fn_3_1C1EC)
    u8 CanStartTalk();     // CMyPlayer_2 fn_3_2D4D8
    void StartTalk();      // opens the keyboard for a chat line (fn_3_2D510)
    void CancelInput();    // fn_3_33EA4, in CPlayer.cpp (placeholder)

    /* 0x3AC */ u8 unk3AC[0x6C];
    /* 0x418 */ PlayerPad mPad;
    /* 0x420 */ u8 unk420[0x23];
    /* 0x443 */ u8 mWarping;
    /* 0x444 */ u8 unk444[0x2A4];
    /* 0x6E8 */ void* mMenu; // the menu system (main.dol), placeholder
};

// An action state of the local player (CControllablePlayer.cpp). GetId
// identifies the state (0 by default); e.g. 8 = StateCCPWaitMessage, which
// the client sits in while waiting for the host's answer to a request.
class ActionStateCCP : public TState<CControllablePlayer> {
public:
    virtual int GetId(); // slot 0x14
};

#endif
