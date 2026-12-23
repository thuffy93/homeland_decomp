// The devil's curse spell (alone and client): a cursed shot to the target,
// which is hit after a delay that grows with distance.
// NONMATCHING: Enter (97.8%): the delay argument is narrowed after the other
// arguments are set up in the original. That is what an s16 passed to an unsigned
// parameter gives: with EffectCCrShot's constructor taking "u32 frames" (Effect.h;
// MotionStateCCTechShot passes it a u32 field) and
//     s16 delay = AtLeast(CreatureDistance(owner, target), 1);
// (an inline maximum of two s16s, "a > b ? a : b") Enter is exact. With an int
// parameter no form of the delay (s16 or int, ternary, if or inline) gets there.
#include "game/StateCC.h"
#include "game/Effect.h"

f32 CreatureDistance(CCreature* from, CCreature* to); // fn_3_86054 (placeholder)

static const EffectSpec sCurseSpec = {0x5D7, 0, -1, 1.0f, 9, 2, 1, 5, 0, 1};

class MotionStateCCSpellDevilCurse : public MotionStateCCTechnique {
public:
    MotionStateCCSpellDevilCurse(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
};

MotionStateCCSpellDevilCurse::MotionStateCCSpellDevilCurse(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    if (targets->mCount == 1 && (*targets)[0].mKind == 0x10) {
        mMotion = 0x86;
    } else {
        mMotion = 0x85;
    }
}

void MotionStateCCSpellDevilCurse::Enter(CCreature* owner) {
    Prepare(owner);
    EffectSpec spec = sCurseSpec;
    spec.mStart = mPlayer.GetFrame();
    CCreature* target = FindCreature(mTargets[0].GetId());
    if (!target) {
        HANG();
    }
    int delay = (int)CreatureDistance(owner, target);
    delay = (s16)delay > 1 ? delay : 1;
    mTargets[0].Apply(owner, spec.mStart + delay, &mParam);
    EffectPtr<EffectCCrShot> shot;
    shot.Set(new (4) EffectCCrShot(&spec, owner, target, 4, (s16)delay));
}

void MotionStateCCSpellDevilCurse::Update(CCreature* owner) {
    MotionStateCCMES::Update(owner);
}

void MotionStateCCSpellDevilCurse::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
}

int MotionStateCCSpellDevilCurse::GetId() {
    return 0x5A;
}
