// The local player is shown a gift (alone and client): faces the giver;
// while waiting for the host it repeats a message every 120 frames.
// Cancel declines (message 0x110); any face button opens chat if allowed.
#include "game/StateCC.h"
#include "game/StateCCP.h"
#include "game/NetMsg.h"

extern "C" int gNotFirstPlay;                       // 0: the first-play adventure, 1: every other scene
extern const char* const gMsgGiftWait; // message table entry (placeholder name)

// Taking the pad through a call (not &owner->mPad) keeps it in a register
// across the pad checks, as in the original.
static inline PlayerPad* PadOf(CControllablePlayer* p) { return &p->mPad; }

class StateCCPShowGift : public ActionStateCCP {
public:
    virtual void Update(CControllablePlayer* owner);
    virtual void Enter(CControllablePlayer* owner);
    virtual void Exit(CControllablePlayer* owner);
    virtual int GetId();

    /* 0x4 */ CCreature* mGiver;
    /* 0x8 */ s16 mTimer;
    /* 0xA */ s8 mWaiting;
};

void StateCCPShowGift::Enter(CControllablePlayer* owner) {
    if (mWaiting) {
        return;
    }
    if (!mGiver) {
        if (gNotFirstPlay && owner->CanStartTalk()) {
            owner->StartTalk();
        }
        return;
    }
    f32 angle;
    AngleBetween(&angle, owner, mGiver);
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing = angle;
    }
    if (!(owner->mFlags23 & 0x10)) {
        owner->mFacing2E8 = owner->mFacing;
    }
    owner->SetControl(0, 0, 0, 0);
}

void StateCCPShowGift::Update(CControllablePlayer* owner) {
    if (mWaiting) {
        if (mTimer <= 0) {
            FloatText* text = &owner->mFloatText;
            text->ShowColored(gMsgGiftWait, gFloatTextColor);
            mTimer = 120;
        }
        mTimer--;
    }
    SetPadMode(1, &owner->mPad);
    if (PadCancelHeld(PadOf(owner))) {
        u16 id = owner->mId;
        if (NetMsgBegin(0x110)) {
            NetMsgWriteU16(id);
            NetMsgEnd();
        }
    } else if (PadAnyFaceHeld(PadOf(owner)) && owner->mType == 0x4011 && gNotFirstPlay && owner->CanStartTalk()) {
        owner->StartTalk();
    }
}

void StateCCPShowGift::Exit(CControllablePlayer* owner) {}

int StateCCPShowGift::GetId() {
    return 0xA;
}
