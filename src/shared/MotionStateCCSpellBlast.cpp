// The "blast" spells (alone and client): targets are hit 4 frames apart,
// in list order.
// NONMATCHING: GetHitFrame (97.6%): the original forms the element address
// with add + lhz 0xA0 (ours: addi + lhzx); see MotionStateCCFeatSlashAround.
#include "game/StateCC.h"

class MotionStateCCSpellBlast : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual int GetHitFrame(CCreature* owner, CCreature* target);
};

void MotionStateCCSpellBlast::Enter(CCreature* owner) {
    Prepare(owner);
    ApplyTargetsAtHitFrame(owner);
}

int MotionStateCCSpellBlast::GetHitFrame(CCreature* owner, CCreature* target) {
    int count;
    int frame;
    switch (mTechnique) {
    case 0xC1:
        frame = 0x36;
        break;
    case 0xC2:
        frame = 0x36;
        break;
    case 0xC3:
        frame = 0x36;
        break;
    case 0xF4:
        frame = 0x36;
        break;
    }
    count = mTargets.mCount;
    for (u32 i = 0; i < count; i++) {
        if ((int)i >= count) {
            HANG();
        }
        if (FindCreature(mTargets.mItems[i].GetId()) == target) {
            return frame;
        }
        frame += 4;
    }
    return 0;
}

int MotionStateCCSpellBlast::GetId() {
    return 0x55;
}
