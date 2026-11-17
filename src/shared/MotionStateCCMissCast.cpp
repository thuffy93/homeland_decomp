// A spell or technique fails (alone and client): plays the motion and, on
// the message frame, shows why it failed above the caster.
// NONMATCHING: the constructor (savegpr setup scheduling) and Update, where
// the original re-extends both s16 values before the compare.
#include "game/StateCC.h"

extern "C" const char* const gMsgMissCast4; // placeholder names
extern "C" const char* const gMsgMissCast5;

class MotionStateCCMissCast : public MotionStateCCMES {
public:
    MotionStateCCMissCast(int motion, int technique, u8 reason);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);

    /* 0x98 */ int mTechnique;
    /* 0x9C */ u8 mReason;
};

MotionStateCCMissCast::MotionStateCCMissCast(int motion, int technique, u8 reason) : MotionStateCCMES(motion) {
    mTechnique = technique;
    mReason = reason;
}

void MotionStateCCMissCast::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
}

void MotionStateCCMissCast::Update(CCreature* owner) {
    s16 frame = mPlayer.mMsgFrame;
    if (frame == (s16)mPlayer.GetFrame()) {
        ShowMessage(owner);
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCMissCast::ShowMessage(CCreature* owner) {
    if (mReason == 4) {
        FloatText* text = &owner->mFloatText;
        text->ShowColored(gMsgMissCast4, gFloatTextColor);
    } else if (mReason == 5) {
        FloatText* text = &owner->mFloatText;
        text->ShowColored(gMsgMissCast5, gFloatTextColor);
    } else {
        HANG();
    }
}

int MotionStateCCMissCast::GetId() {
    return 0x65;
}
