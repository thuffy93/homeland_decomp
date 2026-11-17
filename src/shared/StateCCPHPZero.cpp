// The local player's HP has run out (alone and client). Confirm opens a
// menu (main.dol's list window, with the shared menu frame parts);
// otherwise the player's own handler runs. Leaving clears the menu, or for
// other players the balloon and floating text.
// NONMATCHING: Update (81%): the menu is really built with a new-expression
// (the constructor is main.dol fn_800168CC, not named from REL code yet);
// the argument set-up is scheduled differently.
#include "game/StateCCP.h"

extern "C" {
void* fn_80013694(u32 size);   // menu object allocator (main.dol)
void* fn_80015A68(void* menu); // the menu open on top, if any (main.dol)
void fn_80015854(void* menu);  // close the open menus (main.dol)
void fn_80029D18(int sound);   // play a system sound (main.dol)
void fn_800318A8();            // (main.dol)
}

// The local player (CMyPlayer.cpp). Placeholder names.
class CMyPlayer : public CControllablePlayer {
public:
    void OnHPZero(); // fn_3_2FFE8
};
CMyPlayer* ToMyPlayer(CControllablePlayer* player); // fn_3_322B4: hangs unless kind 0x4011
void ResetPlayerView();                             // fn_3_28E9C

// Menu window frame parts (AmiRingSingleCS.cpp; also used by CMyPlayer's
// menus). Placeholder names.
struct MenuPart {
    u32 unk0;
    u32 unk4;
};
extern MenuPart gMenuPartA, gMenuPartB, gMenuPartC, gMenuPartD, gMenuPartE, gMenuPartF, gMenuPartG;

struct MenuLayout {
    MenuPart* mParts[8];
    void (*mCallback)();
    f32 mWidth;
};

struct MenuPoint {
    MenuPoint() {}
    MenuPoint(s16 ax, s16 ay) {
        x = ax;
        y = ay;
    }
    s16 x;
    s16 y;
};

extern "C" void fn_800168CC(void* menu, const MenuPoint& size, CMyPlayer* owner, void* system,
                            MenuLayout* layout, int a, int b, const MenuPoint& pos, int* c);

MenuLayout sHPZeroLayout = {
    {&gMenuPartG, 0, &gMenuPartB, &gMenuPartD, &gMenuPartF, &gMenuPartA, &gMenuPartC, &gMenuPartE},
    0,
    116.0f,
};
int sHPZeroUnk = 0;

class StateCCPHPZero : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();
};

static inline PlayerPad* PadOf(CControllablePlayer* p) { return &p->mPad; }

void StateCCPHPZero::Enter(CControllablePlayer* owner) {}

void StateCCPHPZero::Update(CControllablePlayer* owner) {
    if (owner->mType == 0x4012) {
        return;
    }
    CMyPlayer* me = ToMyPlayer(owner);
    if (me->unk48 || fn_80015A68(me->mMenu)) {
        return;
    }
    fn_80021EEC(1, &owner->mPad);
    if (PadConfirmHeld(PadOf(me))) {
        fn_80029D18(0x14);
        void* menu = fn_80013694(0x10);
        if (menu) {
            MenuPoint pos;
            pos.x = 0;
            pos.y = 0;
            MenuPoint size;
            size.x = 0x140;
            size.y = 0xF0;
            fn_800168CC(menu, size, me, me->mMenu, &sHPZeroLayout, 4, 1, pos, &sHPZeroUnk);
        }
    } else {
        me->OnHPZero();
    }
}

void StateCCPHPZero::Exit(CControllablePlayer* owner) {
    if (owner->mType == 0x4011) {
        fn_80015854(owner->mMenu);
        ResetPlayerView();
        fn_800318A8();
    } else {
        owner->GetBalloon()->Clear();
        owner->mFloatText.Clear();
    }
}

int StateCCPHPZero::GetId() {
    return 5;
}
