// Standing and facing a creature while it stays within range, telling the
// clients now and then; once it is gone or too far, back to the script's
// "behave". Placeholder names.
#include "game/SCreature.h"
#include "game/HostMsg.h"

extern "C" void fn_800087E0(f32* angle, const Vec2* from, const Vec2* to);
f32 ReachDistance(CCreature* a, CCreature* b); // Creature_2.cpp

// A script value (as in ScriptValue1204A8.cpp).
struct ScriptValue {
    ScriptValue() {}
    int mRaw;
};

class MoveAlgorithmAttention : public MoveAlgorithm {
public:
    MoveAlgorithmAttention(SCreature* owner, f32 range, u16 target);
    virtual void Update();
    virtual void Enter();
    virtual void Exit();
    virtual int V14();
    void Stop();
    // Tells the clients what the owner is watching.
    void Notify() {
        mOwner->mZone->Touch();
        u16 id;
        u16 target;
        target = mTargetId;
        id = mOwner->mId;
        if (BeginHostMsg(0x1A5)) {
            HostWriteU16(id);
            HostWriteU16(target);
            EndHostMsg();
        }
    }

    /* 0x18 */ u16 mTargetId;
    /* 0x1C */ f32 mRange;
    /* 0x20 */ int mTimer; // frames to the next message
};

// Turns the owner toward a creature (unless its facing is locked).
static inline void FaceToward(SCreature* owner, SCreature* target) {
    if (target) {
        Vec2* to = &target->mPos;
        if (owner->mPos != *to) {
            f32 angle;
            fn_800087E0(&angle, &owner->mPos, to);
            if (!(owner->mFlags23 & 0x10)) {
                owner->mFacing = angle;
            }
        }
    }
}

MoveAlgorithmAttention::MoveAlgorithmAttention(SCreature* owner, f32 range, u16 target) : MoveAlgorithm(owner) {
    mTargetId = target;
    if (range < 0.0001f) {
        mRange = 999999.0f;
    } else {
        mRange = range;
    }
}

void MoveAlgorithmAttention::Enter() {
    if (mTargetId != 0xFFFF) {
        SCreature* target = mOwner->mZone->Find(mTargetId);
        mOwner->Face(target);
#ifdef MODULE_SERVER
        Notify();
#else
        // (written out: the inline gives the two IDs the other registers)
        mOwner->mZone->Touch();
        u16 id;
        u16 to;
        to = mTargetId;
        id = mOwner->mId;
        if (BeginHostMsg(0x1A5)) {
            HostWriteU16(id);
            HostWriteU16(to);
            EndHostMsg();
        }
#endif
        mTimer = 1;
    }
}

void MoveAlgorithmAttention::Update() {
    SCreature* target = mOwner->mZone->Find(mTargetId);
    if (!target) {
        Stop();
        return;
    }
    if (ReachDistance(mOwner->Base(), target->Base()) > mRange) {
        Stop();
        return;
    }
    FaceToward(mOwner, target);
    mTimer -= mOwner->mZone->mFrames;
    if (mTimer < 0) {
        mTimer = 0x5A;
        Notify();
    }
}

void MoveAlgorithmAttention::Exit() {
    if (mOwner->mZone) {
        mOwner->mZone->Touch();
        SCreature* owner = mOwner;
        Angle facing = *(Angle*)&owner->mFacing;
#ifdef MODULE_SERVER
        u16 id = owner->mId;
        f32 x = owner->mPos.x;
        f32 y = owner->mPos.y;
#else
        f32 x = owner->mPos.x;
        f32 y = owner->mPos.y;
        u16 id = owner->mId;
#endif
        if (BeginHostMsg(0x188)) {
            HostWriteU16(id);
            HostWriteU8(0);
            HostWriteFloat(x);
            HostWriteFloat(y);
            HostWriteFloat(facing.value);
            EndHostMsg();
        }
    }
}

void MoveAlgorithmAttention::Stop() {
    mTargetId = 0xFFFF;
    ToNull();
    mOwner->CallMethod("behave", 0, 0);
}

int MoveAlgorithmAttention::V14() {
    return 0xC;
}
