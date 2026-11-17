// The "exchange life" feat (alone and client): a shot from the target to
// the caster and one back.
// Matches (3/3); kept NonMatching until main.dol names fn_80017D98
// (operator new(u32, int)) so the link resolves __nw__FUli.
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
    EffectSpec spec = sExchangeLifeSpec;
    EffectPtr<EffectCCrShot> shot;
    CCreature* target = FindCreature(mTargets[0].mId);
    if (!target) {
        HANG();
    }
    spec.mVariant = 6;
    shot.Set(new (4) EffectCCrShot(&spec, target, owner, 4, 0xF));
    spec.mVariant = 7;
    shot.Set(new (4) EffectCCrShot(&spec, owner, target, 4, 0xF));
}

int MotionStateCCFeatExchangeLife::GetId() {
    return 0x51;
}
