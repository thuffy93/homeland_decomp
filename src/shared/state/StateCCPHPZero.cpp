// The local player's HP has run out (alone and client). Confirm opens a
// menu (main.dol's list window, with the shared menu frame parts);
// otherwise the player's own handler runs. Leaving clears the menu, or for
// other players the balloon and floating text.
#include "game/StateCCP.h"
#include "game/main/Menu.h"

extern "C" {
void* OpenMenuCount(void* menu); // the menu open on top, if any (main.dol)
void CloseAllMenus(void* menu);  // close the open menus (main.dol)
void PlaySystemSound(int sound);   // play a system sound (main.dol)
void ResetMessageLog();            // (main.dol)
}

void ResetPlayerView();                             // fn_3_28E9C

// Menu window frame parts (AmiRingSingleCS.cpp; also used by CMyPlayer's
// menus). Placeholder names.
struct MenuPart {
    u32 unk0;
    u32 unk4;
};
extern MenuPart gMenuPartA, gMenuPartB, gMenuPartC, gMenuPartD, gMenuPartE, gMenuPartF, gMenuPartG;

MenuLayout sHPZeroLayout = {
    {&gMenuPartG, 0, &gMenuPartB, &gMenuPartD, &gMenuPartF, &gMenuPartA, &gMenuPartC, &gMenuPartE},
    0,
    116.0f,
};

class StateCCPHPZero : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();
};

// A MenuPoint built in place for an argument.
struct Point : MenuPoint {
    Point(u16 ax, u16 ay) {
        x = ax;
        y = ay;
    }
};

static inline MenuStack* StackOf(CMyPlayer* p) {
    return (MenuStack*)p->mMenu;
}

static inline PlayerPad* PadOf(CControllablePlayer* p) { return &p->mPad; }

void StateCCPHPZero::Enter(CControllablePlayer* owner) {}

void StateCCPHPZero::Update(CControllablePlayer* owner) {
    if (owner->mType == 0x4012) {
        return;
    }
    CMyPlayer* me = ToMyPlayer(owner);
    if (me->mAbsentFlags || OpenMenuCount(me->mMenu)) {
        return;
    }
    SetPadMode(1, &owner->mPad);
    if (PadConfirmHeld(PadOf(me))) {
        PlaySystemSound(0x14);
        new MenuRing(Point(0x140, 0xF0), me, StackOf(me), &sHPZeroLayout, 4, 1, Point(0, 0), "");
    } else {
        me->OnHPZero();
    }
}

void StateCCPHPZero::Exit(CControllablePlayer* owner) {
    if (owner->mType == 0x4011) {
        CloseAllMenus(owner->mMenu);
        ResetPlayerView();
        ResetMessageLog();
    } else {
        owner->GetBalloon()->Clear();
        owner->mFloatText.Clear();
    }
}

int StateCCPHPZero::GetId() {
    return 5;
}
