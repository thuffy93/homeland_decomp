// The "divide" feat (alone and client): the caster's partner creature (the
// target's ID, 0xFFFF for none) becomes a clone that appears at the caster
// and walks to its spot.
#include "game/StateCC.h"

class MotionStateCCFeatDivide : public MotionStateCCTechniqueOpMsg {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    CCreature* Partner();
};

// A creature's ID (the local keeps the registers of Enter: see CastLightning).
static inline u16 IdOf(const CCreature* c) {
    u16 id = c->mId;
    return id;
}

void MotionStateCCFeatDivide::Enter(CCreature* owner) {
    MotionStateCCTechniqueOpMsg::Enter(owner);
    CCreature* partner = Partner();
    if (partner) {
        partner->ChangeMotion(new (partner) MotionStateCCDivideMove(mPlayer.GetFrame(), IdOf(owner), partner->mPos));
    }
}

void MotionStateCCFeatDivide::Update(CCreature* owner) {
    s16 frame = mPlayer.CurFrame();
    if (frame >= mPlayer.GetFrame()) {
        mPlayer.GetFrame();
    }
    MotionStateCCTechniqueOpMsg::Update(owner);
}

void MotionStateCCFeatDivide::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
}

CCreature* MotionStateCCFeatDivide::Partner() {
    u16 id = *(const u16*)mTargets[0].mRaw;
    CCreature* partner = 0;
    if (id != 0xFFFF) {
        partner = FindCreature(id);
    }
    return partner;
}

int MotionStateCCFeatDivide::GetId() {
    return 0x4F;
}
