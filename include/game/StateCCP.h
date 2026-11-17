#ifndef GAME_STATECCP_H
#define GAME_STATECCP_H

#include "types.h"
#include "game/NetMsg.h"

// Facing angle from one point toward another (main.dol, atan2-based).
extern "C" void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);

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
};

inline u8 PadCancelHeld(PlayerPad* pad) {
    return fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mButtons >> 9) & 1 : 0;
}

inline u8 PadAnyFaceHeld(PlayerPad* pad) {
    return fn_80022DE0(pad) ? (lbl_8030A138[pad->mPort].mButtons & 0xF) != 0 : 0;
}

class CControllablePlayer;

// Moves a creature to a point (creature+0x88); the 0x188 move message
// drives it too. Placeholder names.
class CreatureMover {
public:
    void Start(CControllablePlayer* creature, const Vec2* to, const f32* angle, int a, int b, int c, f32 speed);
};

// The local player (CControllablePlayer.cpp). Only the fields used so far.
class CControllablePlayer {
public:
    void ReturnToNormal(); // back to StateCCPNormal (fn_3_1C1EC)
    u8 CanStartTalk();     // CMyPlayer_2 fn_3_2D4D8
    void StartTalk();      // opens the keyboard for a chat line (fn_3_2D510)

    /* 0x00 */ u16 mId;     // network object ID
    /* 0x02 */ u8 unk2[2];
    /* 0x04 */ u16 mType;   // 0x4011 for this player kind
    /* 0x06 */ u8 unk6[0x22];
    /* 0x28 */ Vec2 mPos;
    /* 0x30 */ u8 unk30[0x58];
    /* 0x88 */ CreatureMover mMover;
    /* 0x89 */ u8 unk89[0x19];
    /* 0xA2 */ s8 mMoving; // non-zero while the mover runs
    /* 0xA3 */ u8 unkA3[0x375];
    /* 0x418 */ PlayerPad mPad;
};

// State of an owner object T (the player's action states use
// TState<CControllablePlayer>). The vtable pointer comes first; states add
// their own data after it. The base virtuals are defined in
// CControllablePlayer.cpp (all empty). Slot names are placeholders.
template <class T>
class TState {
public:
    virtual void Update(T* owner); // slot 0x08, per frame
    virtual void Enter(T* owner);  // slot 0x0C
    virtual void Exit(T* owner);   // slot 0x10
};

// An action state of the local player (CControllablePlayer.cpp). GetId
// identifies the state (0 by default); e.g. 8 = StateCCPWaitMessage, which
// the client sits in while waiting for the host's answer to a request.
class ActionStateCCP : public TState<CControllablePlayer> {
public:
    virtual int GetId(); // slot 0x14
};

#endif
