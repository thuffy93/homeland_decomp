// A creature's parameter changes (alone and client): on the motion's
// message frame (or on exit if that was skipped) plays a reaction and shows
// the change above it.
#include "game/StateCC.h"

extern "C" int ItemFormat(char* buf, int size, const char* fmt, ...); // Item.cpp
void MotionEffectStart(int motion, CCreature* creature); // fn_3_5AC60 (placeholder)
void MotionEffectSound(int motion, CCreature* creature); // fn_3_5AD54 (placeholder)

class MotionStateCCParamChanged : public MotionStateCCMES {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);
    void ShowChange(CCreature* owner);

    /* 0x98 */ const char* mFormat; // null = no text
    /* 0x9C */ int mValue;
    /* 0xA0 */ u8 mReaction; // 0x21 = none
    /* 0xA4 */ int mReactionFlag;
};

void MotionStateCCParamChanged::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
}

void MotionStateCCParamChanged::Exit(CCreature* owner) {
    s16 frame = mPlayer.CurFrame();
    if (frame <= (s16)mPlayer.GetFrame()) {
        ShowChange(owner);
    }
    MotionStateCCMES::Exit(owner);
}

void MotionStateCCParamChanged::Update(CCreature* owner) {
    s16 frame = mPlayer.CurFrame();
    if (frame == (s16)mPlayer.GetFrame()) {
        ShowChange(owner);
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCParamChanged::ShowMessage(CCreature* owner) {
    ShowChange(owner);
    MotionEffectStart(mMotion, owner);
    MotionEffectSound(mMotion, owner);
}

void MotionStateCCParamChanged::ShowChange(CCreature* owner) {
    if (mReaction != 0x21) {
        owner->mCondition.Play(mReaction, (s8)mReactionFlag);
    }
    if (mFormat) {
        char text[0x40];
        ItemFormat(text, 0x40, mFormat, mValue);
        FloatText* ft = &owner->mFloatText;
        ft->unk90 = 0;
        u32 color = gFloatTextColor;
        ft->ShowParam(text, &color);
    }
}

int MotionStateCCParamChanged::GetId() {
    return 0x63;
}
