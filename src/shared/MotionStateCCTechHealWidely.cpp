// The wide-area healing technique (alone and client): techniques 8 and 9
// show a healing effect on the caster (a different look when its weapon
// kind is 4); targets are healed as the effect reaches them.
#include "game/StateCC.h"
#include "game/Effect.h"

f32 CreatureDistance(CCreature* from, CCreature* to); // fn_3_86054 (placeholder)

static const EffectSpec sHealWidelySpec = {0x61B, 0, -1, 1.0f, 7, 2, 1, 0, 0x101, 0};

static inline s16 MinS16(s16 a, s16 b) { return a < b ? a : b; }

class MotionStateCCTechHealWidely : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual s16 GetHitFrame(CCreature* owner, CCreature* target);
};

void MotionStateCCTechHealWidely::Enter(CCreature* owner) {
    Prepare(owner);
    switch (mTechnique) {
    case 8:
    case 9: {
        EffectSpec spec = sHealWidelySpec;
        switch (owner->mModel->GetWeaponKind()) {
        case 4:
            spec.unkC = 9;
            break;
        }
        EffectPtr<EffectCCrShotHeal> heal;
        heal.Set(new (4) EffectCCrShotHeal(&spec, owner, owner, spec.unkC));
        break;
    }
    }
    ApplyTargetsAtHitFrame(owner);
}

s16 MotionStateCCTechHealWidely::GetHitFrame(CCreature* owner, CCreature* target) {
    f32 distance = CreatureDistance(owner, target);
    f32 now = mPlayer.GetFrame();
    s16 frame = now + distance;
    return MinS16(frame, 50);
}

int MotionStateCCTechHealWidely::GetId() {
    return 0x2F;
}
