// Standing still near a creature (a monster in trouble waits by its guard;
// once that one is gone it walks home). Placeholder names.
#include "game/SCreature.h"
#include "game/Camera.h"
#include "game/StateS.h"

extern "C" void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);

class MoveAlgorithmTowardPoint : public MoveAlgorithm {
public:
    MoveAlgorithmTowardPoint(SCreature* owner, const Vec2* point);
    virtual int V14();
    /* 0x18 */ Vec2 mPoint;
};

// A script value (as in ScriptValue1204A8.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
};

MoveAlgorithmTroubleStop::MoveAlgorithmTroubleStop(SCreature* owner, SCreature* target) : MoveAlgorithm(owner) {
    if (!target) {
        HANG();
    }
    mTargetId = target->mId;
}

void MoveAlgorithmTroubleStop::Enter() {
    SCreature* target = mOwner->mZone->Find(mTargetId);
    if (target) {
        Vec2* to = &target->mPos;
        SCreature* owner = mOwner;
        if (owner->mPos != *to) {
            f32 angle;
            fn_800087E0(&angle, &owner->mPos, to);
            if (!(owner->mFlags23 & 0x10)) {
                owner->mFacing = angle;
            }
        }
    }
    mOwner->StartAction();
}

void MoveAlgorithmTroubleStop::Update() {
    if (((u8*)mOwner->V4C())[1] == 1) {
        OnBlocked();
        return;
    }
    SZone* zone = mOwner->mZone;
    if (!((Camera*)zone)->GetField()) {
        HANG();
    }
    SCreature* target = zone->Find(mTargetId);
    SMonster* monster = AsMonster(mOwner);
    if (!target || target->mHp <= 0 || !target->CanGuard()) {
        if (monster) {
            monster->SetMove(new (monster) MoveAlgorithmTowardPoint(monster, &monster->mHome));
        } else {
            ToNull();
            mOwner->CallMethod("behave", 0, 0);
        }
    } else {
        mOwner->StartAction();
    }
}

int MoveAlgorithmTroubleStop::V14() {
    return 3;
}
