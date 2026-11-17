// A technique that fires a beam at each target (alone and client), after
// showing its operation message; the spec comes from the constructing
// code.
// NONMATCHING: Enter (98%): register allocation of the loop differs (this,
// owner, index and target in other saved registers).
#include "game/StateCC.h"
#include "game/Effect.h"

class MotionStateCCTechBeam : public MotionStateCCTechniqueOpMsg {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();

    /* 0x470 */ EffectSpec mSpec;
    /* 0x484 */ int mBeamA;
};

void MotionStateCCTechBeam::Enter(CCreature* owner) {
    Prepare(owner);
    ShowOpMessage(owner);
    mSpec.unk4 = mPlayer.GetFrame();
    for (u32 i = 0; i < mTargets.mCount; i++) {
        mTargets[i].Apply(owner, mPlayer.GetFrame(), &mParam);
        CCreature* target = FindCreature(mTargets[i].GetId());
        if (!target) {
            HANG();
        }
        EffectPtr<EffectCCrBeam> beam;
        beam.Set(new (4) EffectCCrBeam(&mSpec, owner, target->mBeamNode, mBeamA));
    }
}

int MotionStateCCTechBeam::GetId() {
    return 0x2D;
}
