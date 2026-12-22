// The "heal" feat (alone and client): a healing shot to the single target
// (its look depends on the technique and the caster's weapon kind); the
// target is healed when the shot arrives.
// NONMATCHING: GetHitFrame (90%): one extsh too many. The original returns
// EffectCCrShotHeal::TravelFrames's result as it is, so that returns an s16
// (Effect.h has an int); with that this file matches.
#include "game/StateCC.h"
#include "game/Effect.h"

static const EffectSpec sHealSpec = {0x61B, 0, -1, 1.0f, 7, 2, 1, 0, 0x101, 0};

class MotionStateCCFeatHeal : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual s16 GetHitFrame(CCreature* owner, CCreature* target);
    static void HealNow(CCreature* actor, ActionTargetList* targets);
};

void MotionStateCCFeatHeal::Enter(CCreature* owner) {
    if (mTargets.mCount != 1) {
        HANG();
    }
    CCreature* target = FindCreature(mTargets[0].GetId());
    Prepare(owner);
    EffectSpec spec = sHealSpec;
    switch (mTechnique) {
    case 0xA:
        spec.mVariant = 1;
        break;
    case 0xB:
    case 0xA2:
        spec.mVariant = 2;
        break;
    }
    switch (owner->mModel->GetWeaponKind()) {
    case 4:
        spec.unkC = 9;
        break;
    }
    int kind = 4;
    if (target == owner) {
        kind = spec.unkC;
    }
    EffectPtr<EffectCCrShotHeal> heal;
    heal.Set(new (4) EffectCCrShotHeal(&spec, owner, target, kind));
    s16 frame = GetHitFrame(owner, target);
    mTargets[0].Apply(owner, frame, &mParam);
}

s16 MotionStateCCFeatHeal::GetHitFrame(CCreature* owner, CCreature* target) {
    return EffectCCrShotHeal::TravelFrames(owner, target);
}

void MotionStateCCFeatHeal::HealNow(CCreature* actor, ActionTargetList* targets) {
    FindCreature((*targets)[0].mId);
    ActionParam param = {1, 0x9B};
    (*targets)[0].Apply(actor, 0, &param);
}

int MotionStateCCFeatHeal::GetId() {
    return 0x3C;
}
