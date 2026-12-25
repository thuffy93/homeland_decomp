// The local player is bound (alone and client). Bound by both hands and
// feet, or by the hands while the feet are free, it asks the host to
// escape (0x147); otherwise it may struggle (0x150), break free by chance,
// or ask to escape. Entering checks whether any binder is still alive.
#include "game/StateCC.h"
#include "game/StateCCP.h"
#include "game/Camera.h"

extern "C" {
struct PadInfo {
    u8 unk0[2];
    u8 mFlags; // bit 1: camera mode
};
PadInfo* FindFrameById(int a);                      // (main.dol)
void* OpenMenuCount(void* menu);                    // the menu open on top, if any (main.dol)
void CloseAllMenus(void* menu);                     // close the open menus (main.dol)
extern u8 gRandom[];                         // random generator (main.dol)
u8 RandomPercent(void* rng, int percent);           // chance (main.dol)
int fn_8001A938(void* rng, int lo, int hi);       // random in range (main.dol)
}
extern int gInputLocked;
extern CCreature* gLocalPlayer;

u8 CanControlCamera(CCreature* creature);                   // fn_3_23A40 (placeholder)
void* FindBindEscape(CControllablePlayer* player);          // fn_3_3425C (placeholder)
void BreakBind(CControllablePlayer* player, const void* escape);  // fn_3_1BFC0 (placeholder)
void StruggleBind(CControllablePlayer* player);             // fn_3_1C488 (placeholder)

// Walks the creatures binding a player (BindCCrIteratorPl.cpp). Placeholder.
class BindCCrIteratorPl {
public:
    u8 Done();                                      // fn_3_38704
    void Next();                                    // fn_3_38724
    CCreature* Get();                               // fn_3_3880C

    /* 0x0 */ void* mVtbl;
    /* 0x4 */ CControllablePlayer* mPlayer;
    /* 0x8 */ s8 mIndex;
    /* 0xC */ int mKind;
};

// The creatures binding a player from near.
class NearBindCCrIteratorPl : public BindCCrIteratorPl {
public:
    NearBindCCrIteratorPl(CControllablePlayer* player); // fn_3_3883C
};

class StateCCPBindMenu : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();

    /* 0x4 */ u8 mCameraMode;
};

static inline void RequestEscape(CControllablePlayer* owner, u8 how) {
    u16 id = owner->mId;
    if (NetMsgBegin(0x147)) {
        NetMsgWriteU16(id);
        NetMsgWriteU8(how);
        NetMsgEnd();
    }
    ChangeState(owner, new (owner) StateCCPWaitMessage);
}

static inline CMyPlayer* MyPlayerOrNull(CControllablePlayer* player) {
    if (player->mType == 0x4011) {
        return (CMyPlayer*)player;
    }
    return 0;
}

void StateCCPBindMenu::Update(CControllablePlayer* owner) {
    if (gInputLocked != 0) {
        return;
    }
    if (FindFrameById(3) != 0) {
        u8 mode = (FindFrameById(3)->mFlags >> 1) & 1;
        if (mode != mCameraMode && mode != 0 && owner->mType == 0x4011 && CanControlCamera(owner)) {
            CMyPlayer* local = (CMyPlayer*)gLocalPlayer;
            bool busy = false;
            if (local->mBindViewActive != 0 && local->mBindViewFrame >= 4) {
                busy = true;
            }
            if (!busy) {
                gCamera.mFollow.ResetDistance();
            }
        }
    }
    u8 hands = owner->mCondition.mSlots[2];
    if (hands == 4 && owner->mShownCondition.mSlots[2] == 4) {
        RequestEscape(owner, 2);
        return;
    }
    if (owner->mCondition.mSlots[1] == 1 && owner->mShownCondition.mSlots[1] == 1) {
        if (hands == 3) {
            RequestEscape(owner, 1);
            return;
        }
        if (RandomPercent(gRandom, 0x1C) && (owner->V74() || owner->V78())) {
            u16 id = owner->mId;
            if (NetMsgBegin(0x150)) {
                NetMsgWriteU16(id);
                NetMsgEnd();
            }
            return;
        }
        int roll = fn_8001A938(gRandom, 0, 100);
        if (roll < 50) {
            void* escape = FindBindEscape(owner);
            if (escape) {
                BreakBind(owner, escape);
            } else {
                RequestEscape(owner, 6);
            }
        } else if (roll < 70) {
            StruggleBind(owner);
        } else {
            RequestEscape(owner, 6);
        }
        return;
    }
    if (!OpenMenuCount(owner->mMenu)) {
        owner->V128();
    }
}

void StateCCPBindMenu::Enter(CControllablePlayer* owner) {
    if (FindFrameById(3) != 0) {
        mCameraMode = (FindFrameById(3)->mFlags >> 1) & 1;
    } else {
        mCameraMode = 0;
    }
    CMyPlayer* me = MyPlayerOrNull(owner);
    if (me) {
        me->mBindersDown = 1;
        for (NearBindCCrIteratorPl it(me); !it.Done(); it.Next()) {
            CCreature* binder = it.Get();
            if (binder && binder->mHp > 0) {
                me->mBindersDown = 0;
                break;
            }
        }
    }
}

void StateCCPBindMenu::Exit(CControllablePlayer* owner) {
    CloseAllMenus(owner->mMenu);
}

int StateCCPBindMenu::GetId() {
    return 2;
}
