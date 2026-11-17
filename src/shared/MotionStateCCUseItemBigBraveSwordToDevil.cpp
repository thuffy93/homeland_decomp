// Using the big brave sword against a devil (alone and client): shows the
// sword and hits the single target at once.
#include "game/StateCC.h"
#include "game/Effect.h"

static EffectSpec sSpec = {0x1687, 0, 0, 1.0f, 4, 0, 1, 0, 0x101, 0};

class MotionStateCCUseItemBigBraveSwordToDevil : public MotionStateCCUseItem {
public:
    MotionStateCCUseItemBigBraveSwordToDevil(int item, const ActionTargetList* targets);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
};

MotionStateCCUseItemBigBraveSwordToDevil::MotionStateCCUseItemBigBraveSwordToDevil(int item,
                                                                                   const ActionTargetList* targets)
    : MotionStateCCUseItem(item, targets) {
    mMotion = 0x98;
    mMode = 1;
}

void MotionStateCCUseItemBigBraveSwordToDevil::Enter(CCreature* owner) {
    DropIfDead(new (4) EffectCCrWeapon(&sSpec, owner));
    FaceTarget(owner);
    if (mTargets.mCount != 1) {
        HANG();
    }
    int frame = mPlayer.GetFrame();
    mTargets[0].Apply(owner, frame, &mParam);
}

int MotionStateCCUseItemBigBraveSwordToDevil::GetId() {
    return 0x28;
}
