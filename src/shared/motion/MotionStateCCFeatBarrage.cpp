// The "barrage" feat (alone and client): hits up to three targets on fixed
// frames 11, 18 and 31 (a fourth falls on the current frame).
#include "game/StateCC.h"

extern "C" const char* const gMsgBarrage; // placeholder name

class MotionStateCCFeatBarrage : public MotionStateCCTechnique {
public:
    MotionStateCCFeatBarrage(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    s16 HitFrame(int i);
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
        if (frame == HitFrame(i)) {
            mTargets[i].Trigger(owner);
        }
    }
    MotionStateCCMES::Update(owner);
}

s16 MotionStateCCFeatBarrage::HitFrame(int i) {
    s16 frames[4] = {11, 18, 31, 0};
    frames[3] = mPlayer.GetFrame();
    return frames[i];
}

int MotionStateCCFeatBarrage::GetId() {
    return 0x48;
}
