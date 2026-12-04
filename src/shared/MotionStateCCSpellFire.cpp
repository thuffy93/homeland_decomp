// The fire spells (alone and client): a fireball to the single target,
// small, medium or large by technique; the target is hit when it lands.
// NONMATCHING: GetHitFrame (99.1%): the frame's extsh and travel + 6 take
// r0/r4 instead of r3/r0. Written as separate statements (no reassociation).
// MotionPlayer::GetFrame returning s16 (StateCC.h; the original's lha
// fits either) makes it exact, but that header belongs to the CCreature
// session and the change moves ten other functions (batch 61).
#include "game/StateCC.h"
#include "game/Effect.h"

// Unreferenced in this unit; kept as in the original.
static const u32 sSpellFireUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};

static const EffectSpec sFireSpec = {0x5F9, 0, -1, 1.0f, 0, 1, 1, 0, 1, 0};

class MotionStateCCSpellFire : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual int GetHitFrame(CCreature* owner, CCreature* target);
};

void MotionStateCCSpellFire::Enter(CCreature* owner) {
    if (mTargets.mCount != 1) {
        HANG();
    }
    mMode = 2;
    Prepare(owner);
    CCreature* target = FindCreature(mTargets[0].GetId());
    Vec3 scale;
    u8 size;
    switch (mTechnique) {
    case 0xB5:
    case 0xB8:
    case 0xF1:
        scale.x = 0.6f;
        scale.y = 0.4f;
        scale.z = 0.5f;
        size = 0;
        break;
    case 0xB6:
    case 0xB9:
        scale.x = 0.85f;
        scale.y = 1.0f;
        scale.z = 0.85f;
        size = 1;
        break;
    case 0xB7:
        scale.x = 1.1f;
        scale.y = 1.8f;
        scale.z = 1.1f;
        size = 2;
        break;
    }
    EffectSpec spec = sFireSpec;
    spec.unk4 = mPlayer.GetFrame();
    spec.mVariant = size;
    EffectPtr<EffectCCrFireShot> fire;
    fire.Set(new (4) EffectCCrFireShot(&spec, owner, target, &scale));
    int frame = GetHitFrame(owner, target);
    mTargets[0].Apply(owner, frame, &mParam);
}

int MotionStateCCSpellFire::GetHitFrame(CCreature* owner, CCreature* target) {
    int t;
    int travel = EffectCCrFireShot::TravelFrames(owner, target);
    int frame = mPlayer.GetFrame();
    t = travel + 6;
    t = (s16)frame + t;
    return (s16)t;
}

int MotionStateCCSpellFire::GetId() {
    return 0x57;
}
