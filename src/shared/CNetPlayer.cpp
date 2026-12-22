// CNetPlayer: a remote player (client). Placeholder names.
// NONMATCHING: all 28 functions written (.text 95%). Its GetCharge and
// GetWeapon overrides are defined in CMyPlayer.cpp and CAbio_2.cpp, where
// the original has them; ToNetPlayer (ToNetPlayer) ends without a blr.
// Open (2026-12-21): VD0 (83%): the instructions match, but the original
// schedules the mShowName load into the prologue, before `stw r31; li r31, 0`
// (the same miss as CControllablePlayer's CanAct). Tried: u8/int/bool/s8
// locals, an else branch, nested ifs, early returns, a return expression,
// a local copy of mShowName, a const self pointer, and (in headers, not
// kept) u8 and bool return types, and the body as a static inline taking a
// const CNetPlayer*; const VD0 changes the symbol name. A lead: in the
// exact SPlayer::CanMeetNow (same shape) the load is scheduled early only
// because the method is const; made non-const it compiles like ours.
#ifdef MODULE_ALONE
#include "alone/CNetPlayer.h"
#endif
#include "game/StateCCP.h"
#include "game/StateCC.h"
#include "game/common.h"

extern "C" {
char* strcpy(char* dst, const char* src);
int CreatureKindClass(int kind); // (placeholder)
void NetPlayerEquip(CNetPlayer* p, int item, s16 frames);
void ClearNetPlayerLevelUpTimer(CNetPlayer* p);
void UpdateNetPlayerLevelUp(CNetPlayer* p);
void RenameNetPlayer(CNetPlayer* p, const char* name);
}
extern CCreature* gLocalPlayer;

CNetPlayer::CNetPlayer(u16 id, int kind, int b, int c, int d, s16 e, s16 f, u8 level, int exp, int name,
                       u8 showName, u8 named, int equips)
    : CPlayer(id, 0x4013, kind, b, c, d, e, f) {
    m414 = 0;
    for (int i = 0; i < 3; i++) {
        mEquips[i] = 0;
    }
    mLevel = level;
    *((u8*)this + 0x346) = mLevel;
    mExp = exp;
    *(int*)((u8*)this + 0x340) = mExp;
    if (CreatureKindClass(kind) == 16) {
        ApplyStats();
    }
    mDelayedMaxHp = GetMaxHp();
    mDelayedMaxPower = GetMaxPower();
    strcpy(mName, (const char*)name);
    mShowLevelUp = 0;
    mNamed = named;
    mShowName = showName;
    if (!mNamed && !mShowName) {
        mLabel.mWidth = 20;
    }
    mLabel.SetText((const char*)name);
    for (int i = 0; i < 3; i++) {
        mEquips[i] = 0;
        int item = ((const u16*)equips)[i];
        if (item) {
            ((void (*)(CNetPlayer*, u16, s16))NetPlayerEquip)(this, item, 0); // (passed as a u16)
        }
    }
    mLevelUpTimer = 0;
}

// Renames the player (only one with a name of its own).
extern "C" void RenameNetPlayer(CNetPlayer* p, const char* name) {
    if (!p->mNamed) {
        while (true) {
        }
    }
    strcpy(p->mName, name);
    p->mLabel.SetText(name);
}

// Puts on an item.
extern "C" void NetPlayerEquip(CNetPlayer* p, int item, s16 frames) {
    if (!item) {
        while (true) {
        }
    }
    int slot = ItemSubtype(item);
    p->mEquips[slot] = item;
    ((AppearanceCPlayer*)p->mModel)->SetSlotTimer(slot, frames);
}

// Takes off an item.
extern "C" void NetPlayerUnequip(CNetPlayer* p, int item, s16 frames) {
    if (!item) {
        while (true) {
        }
    }
    int slot = ItemSubtype(item);
    p->mEquips[slot] = 0;
    ((AppearanceCPlayer*)p->mModel)->SetSlotTimer(slot, frames);
}

extern "C" {
extern int lbl_804D6DA4;                // online (main.dol)
void QueueLevelUp(CNetPlayer* p, u8 from, u8 to); // shows its level-up (alone)
}

void CNetPlayer::V98(int a, int b) {
    CCreature::V98(a, b);
#ifdef MODULE_ALONE
    if (!lbl_804D6DA4 && mShowLevelUp && ((CControllablePlayer*)gLocalPlayer)->GetInputMode() != 7) {
        if (mLevelUpTimer == 0) {
            mLevelFrom = a;
        }
        mLevelUpTimer = 50;
        mLevelTo = b;
    }
#endif
}

extern "C" void ClearNetPlayerLevelUpTimer(CNetPlayer* p) {
    p->mLevelUpTimer = 0;
}

// Counts the level-up delay down (not while the local player is busy);
// offline, the level-up shows when it runs out.
extern "C" void UpdateNetPlayerLevelUp(CNetPlayer* p) {
    if (!p->mShowLevelUp && p->mLevelUpTimer >= 1) {
        ClearNetPlayerLevelUpTimer(p);
    }
    CCreature* me = gLocalPlayer;
    if (p->mLevelUpTimer >= 1 && !me->unk48) {
        p->mLevelUpTimer--;
#ifdef MODULE_ALONE
        if (p->mLevelUpTimer == 0) {
            u8 from = p->mLevelFrom;
            u8 to = p->mLevelTo;
            if (!lbl_804D6DA4 && p->mHp > 0 && to > from) {
                QueueLevelUp(p, from, to);
            }
        }
#endif
    }
}

void CNetPlayer::VDC() {
    CPlayer::VDC();
    UpdateNetPlayerLevelUp(this);
    UpdateModel();
}

extern "C" void PsOn_01FA(CNetPlayer* p, const u8* msg) {
    RenameNetPlayer(p, (const char*)msg + 2);
}

extern "C" void PsOn_01FB(CNetPlayer* p, const u8* msg) {
    if (((const s8*)msg)[2]) {
        p->unk48 |= 2;
    } else {
        p->unk48 &= ~2;
    }
}

// Shows or hides the name label.
extern "C" void PsOn_01FC(CNetPlayer* p, const u8* msg) {
    p->mShowName = !((const s8*)msg)[2];
    int style;
    if (((const s8*)msg)[2]) {
        style = 20;
    } else {
        style = p->mLabel.Width();
    }
    p->mLabel.mWidth = style;
    if (!((const s8*)msg)[2]) {
        p->mLabel.Clear();
    }
}

extern "C" void PsOn_01FD(CNetPlayer* p, const u8* msg) {
    p->mShowLevelUp = msg[2];
}

// The player opened the keyboard.
extern "C" void PsOn_01FE(CNetPlayer* p) {
    Balloon* b = &p->mLabel;
    b->unk104 = 1;
    b->unk100 = 0;
    b->Set("");
    b->unk100 = 0;
}

extern "C" {
void ShowPlayerIcon(CCreature* player, u16 a); // (CPlayer.cpp)
void ShowPlayerIcons(CCreature* player, const u16* text); // (CPlayer.cpp)
void fn_3_AE54(Balloon* b); // (placeholder)
}

extern "C" void PsOn_01FF(CNetPlayer* p, const u16* msg) {
    ShowPlayerIcon(p, msg[1]);
}

extern "C" void PsOn_0200(CNetPlayer* p, const u8* msg) {
    ShowPlayerIcons(p, (const u16*)(msg + 4));
}

// The text typed so far.
extern "C" void PsOn_0201(CNetPlayer* p, const u8* msg) {
    Balloon* b = &p->mLabel;
    b->Clear();
    b->unk104 = 1;
    b->unk100 = 0;
    ShowPlayerIcons(p, (const u16*)(msg + 4));
}

extern "C" void PsOn_0202(CNetPlayer* p) {
    fn_3_AE54(&p->mLabel);
}

// The creature as a remote player (hangs on any other kind).
extern "C" CNetPlayer* ToNetPlayer(CCreature* c) {
    if (c->mType != 0x4013) {
        while (true) {
        }
    }
    return (CNetPlayer*)c;
}


CNetPlayer::~CNetPlayer() {}

extern const char* gCitizenNames[]; // (CCitizen.cpp)

const char* CNetPlayer::GetName() {
    if (!mName[0]) {
        int kind = unk2;
        if (kind == 0) {
            while (true) {
            }
        }
        if (kind >= 0x26C) {
            while (true) {
            }
        }
        return gCitizenNames[kind];
    }
    return mName;
}

int* CNetPlayer::V40() {
    return &m414;
}

u16* CNetPlayer::V48() {
    return mEquips;
}

// Shown on the map while its label is shown and it is alive.
int CNetPlayer::VD0() const {
    int shown = 0;
    if (mShowName && mHp > 0 && !CanGuard()) {
        shown = 1;
    }
    return shown;
}
