// The "teletransport" feat (alone and client): its single target says how
// the caster leaves: warp-out sparkles (mode 1) or a plain effect lasting
// the whole motion (modes 0, 2, 3).
#include "game/StateCC.h"
#include "game/Effect.h"

static const EffectSpec sWarpOutSpec = {0xF6, 0, 0, 1.0f, 8, 0, 1, 0, 1, 0};

class MotionStateCCFeatTeletransport : public MotionStateCCTechnique {
public:
    MotionStateCCFeatTeletransport(int technique, const ActionTargetList* targets);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
};

MotionStateCCFeatTeletransport::MotionStateCCFeatTeletransport(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {}

void MotionStateCCFeatTeletransport::Enter(CCreature* owner) {
    MotionStateCCTechnique::Enter(owner);
    if (mTargets.mCount != 1) {
        HANG();
    }
    if (mTargets[0].mKind != 0x3A) {
        HANG();
    }
    switch (mTargets[0].mRaw[0]) {
    case 1: {
        EffectPtr<EffectCCrWarpOut> warp;
        warp.Set(new (4) EffectCCrWarpOut(&sWarpOutSpec, owner, 0x14));
        break;
    }
    case 0:
    case 2:
    case 3: {
        static EffectSpec sSpec = {0xF6, 0, mPlayer.GetLength(), 1.0f, 8, 0, 1, 0, 1, 0};
        EffectPtr<EffectCCr> effect;
        effect.Set(new (4) EffectCCr(&sSpec, owner));
        break;
    }
    }
}

int MotionStateCCFeatTeletransport::GetId() {
    return 0x3E;
}
