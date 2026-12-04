// Throwing an item at a creature (alone and client): thrown at oneself it
// applies when the motion ends; otherwise the item flies to the target and
// applies on arrival.
// NONMATCHING: Enter (98.1%): the final extsh of start + travel comes right
// after the add instead of after the other argument moves. Tried an s16
// total local (before or after the target reference, declared at the top),
// s16 start, an int travel, an ApplyAt inline with an s16 or int frame.
#include "game/StateCC.h"
#include "game/Effect.h"

int MotionLength(int motion, u16 kind); // fn_3_5B094 (placeholder)

static const ActionParam sThrowItemParam = {6, 0};
static const EffectSpec sThrowItemSpec = {0xF6, 0, -1, 1.0f, 5, 1, 1, 0, 1, 0};

class MotionStateCCThrowItem : public MotionStateCCAction {
public:
    MotionStateCCThrowItem(CCreature* thrower, const ActionTargetList* targets, int item);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
};

MotionStateCCThrowItem::MotionStateCCThrowItem(CCreature* thrower, const ActionTargetList* targets, int item)
    : MotionStateCCAction(targets, &sThrowItemParam, 0x8D, 1) {
    mParam.a = 2;
    mParam.b = item;
    if (thrower == FindCreature(mTargets[0].mId)) {
        mMotion = 0x8D;
    } else {
        mMotion = 0x8E;
    }
}

void MotionStateCCThrowItem::Enter(CCreature* owner) {
    CCreature* target = FindCreature(mTargets[0].GetId());
    FaceTarget(owner);
    if (mTargets.mCount != 1) {
        HANG();
    }
    if (owner == target) {
        u16 kind = owner->unk2;
        mTargets[0].Apply(owner, MotionLength(mMotion, kind), &mParam);
        return;
    }
    int start = MotionLength(0, owner->unk2);
    s16 travel = EffectCCrShotThrow::TravelFrames(owner, target);
    EffectSpec spec = sThrowItemSpec;
    spec.unk4 = start;
    if ((u32)mParam.b == 0x98) {
        spec.mId = 0x613;
    }
    DropIfDead(new (4) EffectCCrShotThrow(&spec, owner, target, 5));
    ActionTarget& t = mTargets[0];
    t.Apply(owner, (s16)(start + travel), &mParam);
}

int MotionStateCCThrowItem::GetId() {
    return 0x24;
}
