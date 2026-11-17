// The frost spell (alone and client): each target is hit at its hit frame
// and gets a frost effect facing the caster.
#include "game/StateCC.h"
#include "game/Effect.h"

static const EffectSpec sFrostSpec = {0x601, 0, 0, 1.0f, 0, 2, 1, 0, 1, 0};

class MotionStateCCSpellFrost : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
};

void MotionStateCCSpellFrost::Enter(CCreature* owner) {
    Prepare(owner);
    EffectSpec spec = sFrostSpec;
    for (u32 i = 0; i < mTargets.mCount; i++) {
        ActionTarget& t = mTargets[i];
        CCreature* target = FindCreature(t.mId);
        int frame = GetHitFrame(owner, target);
        mTargets[i].Apply(target, frame, &mParam);
        DropIfDead(new (4) EffectCCrDirForCr(&spec, target, owner));
    }
}

int MotionStateCCSpellFrost::GetId() {
    return 0x56;
}
