// The "plasma dash" spell (alone and client): when the caster is its own
// first target, it takes the facing stored with that target.
#include "game/StateCC.h"

class MotionStateCCSpellPlasmaDash : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
};

void MotionStateCCSpellPlasmaDash::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
    if (mTargets.mCount > 0 && mTargets[0].GetId() == owner->GetId() && !(mTargets[0].mFlags & 1) &&
        mTargets[0].mFace.mHasFacing) {
        owner->SetFacing(mTargets[0].mFace.mFacing);
    }
    ApplyTargets(owner);
}

int MotionStateCCSpellPlasmaDash::GetId() {
    return 0x59;
}
