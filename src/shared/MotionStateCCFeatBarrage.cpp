// The "barrage" feat (alone and client): hits up to three targets on fixed
// frames 11, 18 and 31 (a fourth falls on the current frame).
// NONMATCHING: HitFrame (90%): the epilogue restores r31 before r0. Exact
// as written once MotionPlayer::GetFrame returns s16 (see SpellFire's note).
#include "game/StateCC.h"

extern "C" const char* const gMsgBarrage; // placeholder name

class MotionStateCCFeatBarrage : public MotionStateCCTechnique {
public:
    MotionStateCCFeatBarrage(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    int HitFrame(int i);
};

MotionStateCCFeatBarrage::MotionStateCCFeatBarrage(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {}

void MotionStateCCFeatBarrage::Enter(CCreature* owner) {
    Prepare(owner);
    for (int i = 0; i < mTargets.mCount; i++) {
        mTargets[i].Apply(owner, HitFrame(i), &mParam);
    }
}

void MotionStateCCFeatBarrage::Exit(CCreature* owner) {}

void MotionStateCCFeatBarrage::Update(CCreature* owner) {
    if ((s16)mPlayer.CurFrame() == 0) {
        FloatText* text = &owner->mFloatText;
        text->ShowParamColored(gMsgBarrage, gFloatTextColor);
    }
    for (int i = 0; i < mTargets.mCount; i++) {
        s16 frame = mPlayer.CurFrame();
        if (frame == (s16)HitFrame(i)) {
            mTargets[i].Trigger(owner);
        }
    }
    MotionStateCCMES::Update(owner);
}

int MotionStateCCFeatBarrage::HitFrame(int i) {
    s16 frames[4] = {11, 18, 31, 0};
    frames[3] = mPlayer.GetFrame();
    return frames[i];
}

int MotionStateCCFeatBarrage::GetId() {
    return 0x48;
}
