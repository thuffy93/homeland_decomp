// The local player's normal state (alone and client): confirm opens the
// main menu; otherwise the player walks under pad control. The HUD tracker
// is updated in input mode 1.
#include "game/StateCC.h"
#include "game/StateCCP.h"

extern "C" {
void* OpenMenuCount(void* menu); // the menu open on top, if any (main.dol)
void CloseAllMenus(void* menu);  // close the open menus (main.dol)
void PlaySystemSound(int sound);   // play a system sound (main.dol)
}
extern int gInputLocked; // placeholder name

class StateCCPNormal : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();
};

static inline PlayerPad* PadOf(CControllablePlayer* p) { return &p->mPad; }

void StateCCPNormal::Enter(CControllablePlayer* owner) {
    owner->mTarget42E = 0xFFFF;
}

void StateCCPNormal::Update(CControllablePlayer* owner) {
    if (gInputLocked != 0) {
        return;
    }
    if (!owner->IsBusy() && !OpenMenuCount(owner->mMenu)) {
        SetPadMode(1, &owner->mPad);
        if (PadConfirmHeld(PadOf(owner))) {
            PlaySystemSound(0x14);
            owner->OpenMainMenu();
            owner->CancelInput();
            owner->SetControl(0, 0, 0, 0);
        } else if (!owner->IsActing() && !((Condition*)(owner->V4C()))->IsActionBlocked()) {
            Vec2 from;
            from.x = owner->mPos.x;
            from.y = owner->mPos.y;
            if (owner->CanWalk()) {
                owner->StartWalk();
            }
            owner->Walk(&from, &owner->mPos, owner->mWalkFlag);
        } else {
            owner->mTarget42E = 0xFFFF;
            owner->CancelInput();
            owner->SetControl(0, 0, 0, 0);
        }
    } else {
        owner->mTarget42E = 0xFFFF;
    }
    if (owner->GetInputMode() == 1 && owner->mType == 0x4011) {
        owner->GetData()->mHud.Update();
    }
}

void StateCCPNormal::Exit(CControllablePlayer* owner) {
    CloseAllMenus(owner->mMenu);
    owner->GetData()->mHud.Close();
}

int StateCCPNormal::GetId() {
    return 1;
}
