// A reflected "absorb" spell hits its caster (alone and client).
#include "game/StateCC.h"

void SpellAbsorbEffect(CCreature* creature, int kind, int amount); // fn_3_496DC (placeholder)
void SpellAbsorbFinish(CCreature* creature, int kind);             // fn_3_49770 (placeholder)

class MotionStateCCSpellAbsorbReflected : public MotionStateCCreature {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);

    /* 0x4 */ int mAmount;
    /* 0x8 */ u8 mKind;
};

void MotionStateCCSpellAbsorbReflected::Enter(CCreature* owner) {
    ShowMessage(owner);
}

void MotionStateCCSpellAbsorbReflected::ShowMessage(CCreature* owner) {
    SpellAbsorbEffect(owner, mKind, mAmount);
    SpellAbsorbFinish(owner, mKind);
}

int MotionStateCCSpellAbsorbReflected::GetId() {
    return 0x6A;
}
