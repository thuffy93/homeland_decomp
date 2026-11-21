// A creature is blocked by something fearsome (alone and client): plays the
// motion, changes expression and plays a reaction as it starts.
#include "game/StateCC.h"

void MotionEffectStart(int motion, CCreature* creature); // fn_3_5AC60 (placeholder)
void MotionEffectSound(int motion, CCreature* creature); // fn_3_5AD54 (placeholder)

class MotionStateCCFearsomeBlocked : public MotionStateCCMES {
public:
    MotionStateCCFearsomeBlocked(int motion, int reaction);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual void ShowMessage(CCreature* owner);
    void PlayReaction(CCreature* owner);

    /* 0x98 */ int mReaction; // 0x21 = none
};

MotionStateCCFearsomeBlocked::MotionStateCCFearsomeBlocked(int motion, int reaction) : MotionStateCCMES(motion) {
    mReaction = reaction;
}

void MotionStateCCFearsomeBlocked::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
    ShowMessage(owner);
}

void MotionStateCCFearsomeBlocked::Update(CCreature* owner) {
    MotionStateCCMES::Update(owner);
}

void MotionStateCCFearsomeBlocked::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
}

void MotionStateCCFearsomeBlocked::ShowMessage(CCreature* owner) {
    owner->SetExpression(0xF, 0x10);
    PlayReaction(owner);
    MotionEffectStart(mMotion, owner);
    MotionEffectSound(mMotion, owner);
}

void MotionStateCCFearsomeBlocked::PlayReaction(CCreature* owner) {
    if (mReaction != 0x21) {
        owner->mCondition.Play(mReaction, 0);
    }
}

int MotionStateCCFearsomeBlocked::GetId() {
    return 0x5E;
}
