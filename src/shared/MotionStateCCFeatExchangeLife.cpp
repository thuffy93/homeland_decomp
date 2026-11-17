// The "exchange life" feat (alone and client): a shot from the target to
// the caster and one back.
// NONMATCHING: Enter (91.7%): ours keeps &shot.mSpec in a saved register;
// the original recomputes sp+0xC for each use (one saved register fewer).
#include "game/StateCC.h"
#include "game/Effect.h"

static const EffectSpec sExchangeLifeSpec = {0x5E5, 0x1E, -1, 1.0f, 4, 1, 1, 6, 1, 0};

class MotionStateCCFeatExchangeLife : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
};

void MotionStateCCFeatExchangeLife::Enter(CCreature* owner) {
    MotionStateCCTechnique::Enter(owner);
    EffectRequest<EffectCCrShot> shot(sExchangeLifeSpec);
    CCreature* target = FindCreature(mTargets[0].mId);
    if (!target) {
        HANG();
    }
    shot.mSpec.mVariant = 6;
    shot.Start(target, owner, 4, 0xF);
    shot.mSpec.mVariant = 7;
    shot.Start(owner, target, 4, 0xF);
}

int MotionStateCCFeatExchangeLife::GetId() {
    return 0x51;
}
