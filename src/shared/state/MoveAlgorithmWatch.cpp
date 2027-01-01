// Standing and watching the nearest creature in range (a monster also
// remembers how far it looks). Placeholder names.
#include "game/SCreature.h"

class MoveAlgorithmWatch : public MoveAlgorithm {
public:
    MoveAlgorithmWatch(SCreature* owner, f32 range, f32 watchRange);
    virtual void Enter();
    virtual void Update();
    virtual int V14();

    /* 0x18 */ f32 mRange;
    /* 0x1C */ f32 mWatchRange;
};

MoveAlgorithmWatch::MoveAlgorithmWatch(SCreature* owner, f32 range, f32 watchRange) : MoveAlgorithm(owner) {
    mRange = range;
    mWatchRange = watchRange;
}

void MoveAlgorithmWatch::Enter() {
    SMonster* monster = AsMonster(mOwner);
    if (monster) {
        monster->mWatchRange = mWatchRange;
    }
}

void MoveAlgorithmWatch::Update() {
    SCreature* target = FindWatched(mOwner, mRange);
    if (target) {
        if (mOwner->mType & 0x40) {
            mOwner->Face(target);
        }
        mOwner->Watch(target);
    } else {
        mOwner->StartAction();
    }
}

int MoveAlgorithmWatch::V14() {
    return 5;
}
