// The "redirect creature" feat (alone and client): the creature is moved to
// the point given by its first target (kind 0x2B), unless told to stay.
#include "game/StateCC.h"

class MotionStateCCFeatRedirectCreature : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual int Unk18();
    virtual void ShowMessage(CCreature* owner);
};

void MotionStateCCFeatRedirectCreature::Enter(CCreature* owner) {
    ShowMessage(owner);
}

void MotionStateCCFeatRedirectCreature::ShowMessage(CCreature* owner) {
    MotionStateCCTechnique::Enter(owner);
    if (mTargets[0].mKind != 0x2B) {
        HANG();
    }
    ActionMove* m = &mTargets[0].mMove;
    if (!m->mStay) {
        owner->mMover.Start(owner, (const Vec2*)m->mPos, &m->mAngle, 1, 0, 0, 0.0f);
    }
}

int MotionStateCCFeatRedirectCreature::GetId() {
    return 0x20;
}

int MotionStateCCFeatRedirectCreature::Unk18() {
    return 0;
}
