// The "blast" spells (alone and client): targets are hit 4 frames apart,
// in list order.
// NONMATCHING: GetHitFrame (92%): the original caches the target count in a
// register and bounds-checks each index against that copy (signed), with
// the element address formed before the ID load.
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
    for (u32 i = 0; i < mTargets.mCount; i++) {
        if (FindCreature(mTargets[i].mId) == target) {
            return frame;
        }
        frame += 4;
    }
    return 0;
}

int MotionStateCCSpellBlast::GetId() {
    return 0x55;
}
