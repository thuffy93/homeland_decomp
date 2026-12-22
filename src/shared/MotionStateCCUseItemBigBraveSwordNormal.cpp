// Using the big brave sword (alone and client): shows the item's effect on the user and hits
// each target as the swing reaches it (later for farther targets, at most
// frame 120).
#include "game/StateCC.h"
#include "game/Effect.h"

f32 CreatureDistance(CCreature* from, CCreature* to); // fn_3_86054 (placeholder)

static EffectSpec sSpec = {0x1685, 0, 0, 1.0f, 4, 0, 1, 0, 0x101, 0};

static inline s16 MinS16(s16 a, s16 b) { return a < b ? a : b; }

class MotionStateCCUseItemBigBraveSwordNormal : public MotionStateCCUseItem {
public:
    MotionStateCCUseItemBigBraveSwordNormal(int item, const ActionTargetList* targets);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    s16 HitFrame(CCreature* owner, CCreature* target);
};

MotionStateCCUseItemBigBraveSwordNormal::MotionStateCCUseItemBigBraveSwordNormal(int item, const ActionTargetList* targets)
    : MotionStateCCUseItem(item, targets) {
    mMotion = 0x97;
    mMode = 0;
}

void MotionStateCCUseItemBigBraveSwordNormal::Enter(CCreature* owner) {
    DropIfDead(new (4) EffectCCrWeapon(&sSpec, owner));
    FaceTarget(owner);
    for (u32 i = 0; i < mTargets.mCount; i++) {
        ActionTarget& t = mTargets[i];
        CCreature* target = FindCreature(t.mId);
        s16 frame = HitFrame(owner, target);
        mTargets[i].Apply(owner, frame, &mParam);
    }
}

s16 MotionStateCCUseItemBigBraveSwordNormal::HitFrame(CCreature* owner, CCreature* target) {
    s16 frame = 70.0 + 1.5 * CreatureDistance(owner, target);
    return MinS16(frame, 120);
}

int MotionStateCCUseItemBigBraveSwordNormal::GetId() {
    return 0x27;
}
