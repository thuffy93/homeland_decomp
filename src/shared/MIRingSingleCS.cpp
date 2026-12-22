// The player's command ring items: ring commands sent to the host, and
// the hand connect, disconnect and turn items. CMyPlayer_2.cpp builds the
// instances. The unit's name is a placeholder (its first class).
// NONMATCHING: MIRingSingleCS::Run (client, 80.8%): the original loads mCommand
// above the register saves, as for a const `this`. It is exact as a const
// method, but Run is virtual, so that means `Run(...) const` in MenuItemRing
// and every ring item (a header and symbol change). A const local pointer to
// `this`, a const mCommand, an s8 mCommand and an inline sender don't do it.
// The unit can't link as it is: its .data is in another order, and flipping
// the alone copy fails alone.rel's SHA-1. It is probably not a source file but
// the tail of CMyPlayer_2.cpp, which it follows directly in both modules: with
// these classes' virtuals defined inline there, MWCC emits the same functions
// and vtables last and in the original's order (tried 2026-12-22).
#ifdef MODULE_ALONE
#include "alone/MIRingSingleCS.h"
#endif
#include "game/StateCCP.h"
#include "game/RelMenuItemRing.h"

extern const char* const lbl_3_rodata_26E8C; // "connect hands" (placeholder)
extern const char* const lbl_3_rodata_26E90; // "let go" (placeholder)
extern const char* const lbl_3_rodata_26E94; // "take the lead" (placeholder)

// The ring commands are online only.
#ifndef MODULE_ALONE
const char* MIRingSingleCS::GetLabel(void* user) {
    return mLabel;
}

int MIRingSingleCS::Run(void* user, Menu* menu) {
    s8 command = mCommand;
    u16 id = ((CCreature*)user)->mId;
    if (NetMsgBegin(0x15C)) {
        NetMsgWriteU16(id);
        NetMsgWriteS8(command);
        NetMsgEnd();
    }
    return 3;
}
#endif

const char* MIRingCHTurn::GetLabel(void* user) {
    return lbl_3_rodata_26E94;
}

// While holding hands (and not leading).
int MIRingCHTurn::IsEnabled(void* user) {
    int enabled = 0;
    CControllablePlayer* p = (CControllablePlayer*)user;
    if (!p->CanGuard() && !p->V74() && p->V78()) {
        enabled = 1;
    }
    return enabled;
}

int MIRingCHTurn::Run(void* user, Menu* menu) {
    u16 id = ((CCreature*)user)->mId;
    if (NetMsgBegin(0x151)) {
        NetMsgWriteU16(id);
        NetMsgEnd();
    }
    return 3;
}

const char* MIRingCHDisconnect::GetLabel(void* user) {
    return lbl_3_rodata_26E90;
}

int MIRingCHDisconnect::IsEnabled(void* user) {
    int enabled = 0;
    CControllablePlayer* p = (CControllablePlayer*)user;
    if (p->V74() || p->V78()) {
        enabled = 1;
    }
    return enabled;
}

int MIRingCHDisconnect::Run(void* user, Menu* menu) {
    u16 id = ((CCreature*)user)->mId;
    if (NetMsgBegin(0x150)) {
        NetMsgWriteU16(id);
        NetMsgEnd();
    }
    return 3;
}

const char* MIRingCHConnect::GetLabel(void* user) {
    return lbl_3_rodata_26E8C;
}

int MIRingCHConnect::IsEnabled(void* user) {
    int enabled = 0;
    CControllablePlayer* p = (CControllablePlayer*)user;
    if (!p->CanGuard() && !p->V74()) {
        enabled = 1;
    }
    return enabled;
}

// Asks the creature pointed at to hold hands, and waits for the host.
int MIRingCHConnect::Run(void* user, Menu* menu) {
    u16 id;
    CControllablePlayer* p = (CControllablePlayer*)user;
    u16 target = 0xFFFF;
    CCreature* t = p->GetData()->mHud.Target();
    if (t) {
        target = t->mId;
    }
    id = p->mId;
    if (NetMsgBegin(0x14F)) {
        NetMsgWriteU16(id);
        NetMsgWriteU16(target);
        NetMsgEnd();
    }
    ChangeState(p, new (p) StateCCPWaitMessage);
    return 3;
}
