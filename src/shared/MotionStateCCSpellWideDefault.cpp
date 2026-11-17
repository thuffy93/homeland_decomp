// Area spells (alone and client): each target is hit later the farther it
// is from the caster.
#include "game/StateCC.h"

s16 MotionLength(int motion, u16 kind);                  // fn_3_5B094 (placeholder)
f32 CreatureDistance(CCreature* from, CCreature* to);    // fn_3_86054 (placeholder)

class MotionStateCCSpellWideDefault : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual int GetHitFrame(CCreature* owner, CCreature* target);
};

void MotionStateCCSpellWideDefault::Enter(CCreature* owner) {
    Prepare(owner);
    ApplyTargetsAtHitFrame(owner);
}

int MotionStateCCSpellWideDefault::GetHitFrame(CCreature* owner, CCreature* target) {
    s16 length = MotionLength(0x88, owner->unk2);
    return length + CreatureDistance(owner, target) / 1.5f;
}

int MotionStateCCSpellWideDefault::GetId() {
    return 0x5D;
}
