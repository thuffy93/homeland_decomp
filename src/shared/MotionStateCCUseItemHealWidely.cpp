// Using a wide-area healing item (alone and client): every target is
// healed when the effect reaches it (the farther, the later, capped at
// frame 50). Item 0x7E has its own motion.
#include "game/StateCC.h"

f32 CreatureDistance(CCreature* from, CCreature* to); // fn_3_86054 (placeholder)

static const ActionParam sHealParam = {6, 0};

static inline s16 MinS16(s16 a, s16 b) { return a < b ? a : b; }

class MotionStateCCUseItemHealWidely : public MotionStateCCAction {
public:
    MotionStateCCUseItemHealWidely(int item, const ActionTargetList* targets);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    s16 HitFrame(CCreature* owner, CCreature* target);

    /* 0x3F0 */ int mItem;
};

MotionStateCCUseItemHealWidely::MotionStateCCUseItemHealWidely(int item, const ActionTargetList* targets)
    : MotionStateCCAction(targets, &sHealParam, 0xE1, 0) {
    mItem = item;
    mParam.a = 2;
    mParam.b = mItem;
    switch (mItem) {
    case 0x7E:
        mMotion = 0x95;
        break;
    default:
        mMotion = 0x8D;
        break;
    }
    mMode = 0;
}

void MotionStateCCUseItemHealWidely::Enter(CCreature* owner) {
    FaceTarget(owner);
    for (u32 i = 0; i < mTargets.mCount; i++) {
        ActionTarget& target = mTargets[i];
        CCreature* creature = FindCreature(target.mId);
        s16 frame = HitFrame(owner, creature);
        mTargets[i].Apply(owner, frame, &mParam);
    }
}

s16 MotionStateCCUseItemHealWidely::HitFrame(CCreature* owner, CCreature* target) {
    f32 distance = CreatureDistance(owner, target);
    f32 now = mPlayer.GetFrame();
    s16 frame = now + distance;
    return MinS16(frame, 50);
}

int MotionStateCCUseItemHealWidely::GetId() {
    return 0x23;
}
