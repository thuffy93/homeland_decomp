// Throwing an object at a point (alone and client): the object lands a
// given height above the ground there (or at the thrower's ground height
// if there is no ground), optionally after a fixed number of frames.
#include "game/StateCC.h"
#include "game/Camera.h"
#include "game/Effect.h"

int MotionLength(int motion, int kind);                 // fn_3_5B094 (placeholder)
extern "C" void fn_80008E84(Vec3* out, const Vec2* in); // (x, 0, y) from a Vec2

static const EffectSpec sThrowSpec = {0, 0, -1, 1.0f, 5, 1, 1, 0, 1, 0};

class MotionStateCCThrow : public MotionStateCCMES {
public:
    MotionStateCCThrow(CCreature* thrower, int object, const Vec2& to, f32 height, int frames);
    virtual void Enter(CCreature* owner);
    virtual int GetId();

    /* 0x98 */ int mObject;
    /* 0x9C */ Vec2 mTo;
    /* 0xA4 */ f32 mHeight;
    /* 0xA8 */ int mFrames; // -1: by distance
};

MotionStateCCThrow::MotionStateCCThrow(CCreature* thrower, int object, const Vec2& to, f32 height, int frames)
    : MotionStateCCMES(0x8E) {
    mObject = object;
    mTo = to;
    mHeight = height;
    mFrames = frames;
}

void MotionStateCCThrow::Enter(CCreature* owner) {
    MotionStateCCMES::Enter(owner);
    int start = MotionLength(0, owner->unk2);
    Vec3 to;
    fn_80008E84(&to, &mTo);
    if (gCamera.GetField()->HasGround(&to)) {
        to.y += mHeight;
    } else {
        to.y = owner->GroundY();
    }
    EffectSpec spec = sThrowSpec;
    spec.mId = mObject;
    spec.unk4 = start;
    EffectCCr* effect;
    if (mFrames != -1) {
        effect = new (4) EffectCCrShotThrow(&spec, owner, &to, mFrames - (s16)start);
    } else {
        effect = new (4) EffectCCrShotThrow(&spec, owner, &to);
    }
    DropIfDead(effect);
}

int MotionStateCCThrow::GetId() {
    return 0x25;
}
