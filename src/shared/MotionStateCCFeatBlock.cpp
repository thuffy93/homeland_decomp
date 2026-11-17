// The "block" feats (alone and client): sets the creature's block level
// from the technique (techniques 0x12-0x17 and 0xA3), then runs the
// technique.
#include "game/StateCC.h"

class MotionStateCCFeatBlock : public MotionStateCCTechnique {
public:
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
};

void MotionStateCCFeatBlock::Enter(CCreature* owner) {
    switch (mTechnique) {
    case 0x12:
    case 0xA3:
        owner->mBlockLevel = 1;
        break;
    case 0x13:
        owner->mBlockLevel = 2;
        break;
    case 0x14:
        owner->mBlockLevel = 3;
        break;
    case 0x15:
        owner->mBlockLevel = 4;
        break;
    case 0x16:
        owner->mBlockLevel = 5;
        break;
    case 0x17:
        owner->mBlockLevel = 6;
        break;
    }
    MotionStateCCTechnique::Enter(owner);
}

void MotionStateCCFeatBlock::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
}

int MotionStateCCFeatBlock::GetId() {
    return 0x31;
}
