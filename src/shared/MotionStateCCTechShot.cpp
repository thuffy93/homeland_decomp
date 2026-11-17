// A technique that fires a shot at each target (alone and client); the
// spec and its two parameters come from the constructing class.
#include "game/StateCC.h"
#include "game/Effect.h"

class MotionStateCCTechShot : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();

    /* 0x3F4 */ EffectSpec mSpec;
    /* 0x408 */ int mShotA;
    /* 0x40C */ int mDelay; // frames until the shot hits
};

void MotionStateCCTechShot::Enter(CCreature* owner) {
    Prepare(owner);
    mSpec.unk4 = mPlayer.GetFrame();
    for (u32 i = 0; i < mTargets.mCount; i++) {
        mTargets[i].Apply(owner, (s16)(mDelay + (s16)mPlayer.GetFrame()), &mParam);
        CCreature* target = FindCreature(mTargets[i].GetId());
        if (!target) {
            HANG();
        }
        EffectPtr<EffectCCrShot> shot;
        shot.Set(new (4) EffectCCrShot(&mSpec, owner, target, mShotA, mDelay));
    }
}

int MotionStateCCTechShot::GetId() {
    return 0x2E;
}
