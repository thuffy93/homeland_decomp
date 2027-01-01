// The "blow around" feat (alone and client): the model spins one full turn
// (eased with a cosine) over frames 14-30 of the motion.
#include "game/StateCC.h"

extern "C" double cos(double);
f32 NormalizeAngle(f32 angle);

// Unreferenced in this unit; kept as in the original.
static const u32 sBlowAroundUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};

class MotionStateCCFeatBlowAround : public MotionStateCCTechnique {
public:
    MotionStateCCFeatBlowAround(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x3F4 */ f32 mStartAngle;
};

MotionStateCCFeatBlowAround::MotionStateCCFeatBlowAround(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {}

void MotionStateCCFeatBlowAround::Enter(CCreature* owner) {
    mMode = 0;
    MotionStateCCTechnique::Enter(owner);
    owner->mTurnFree = 0;
    mStartAngle = owner->mFacing2E8;
}

void MotionStateCCFeatBlowAround::Update(CCreature* owner) {
    int cur = mPlayer.CurFrame();
    s16 frame = cur;
    if (cur >= 14 && frame <= 30) {
        f32 t = 3.1415927f * (frame - 14) / 16.0f;
        f32 c = cos(t);
        owner->mModel->SetAngle(NormalizeAngle(mStartAngle + NormalizeAngle(3.1415927f * (1.0f - c))));
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCFeatBlowAround::Exit(CCreature* owner) {
    owner->mTurnFree = 1;
    MotionStateCCMES::Exit(owner);
}

int MotionStateCCFeatBlowAround::GetId() {
    return 0x42;
}
