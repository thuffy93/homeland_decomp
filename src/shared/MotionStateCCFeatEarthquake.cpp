// The "earthquake" feat (alone and client): shakes the camera for 20 frames
// after the stomp, harder the closer the local player is; targets are hit
// later the further away they are.
#include "game/StateCC.h"
#include "game/Camera.h"

s16 MotionLength(int motion, int kind);               // fn_3_5B094 (placeholder)
f32 CreatureDistance(CCreature* from, CCreature* to); // fn_3_86054 (placeholder)
extern "C" const char* const gMsgEarthquake;          // placeholder names

extern CCreature* gLocalPlayer;

// Distance between the two creatures' edges.
static inline f32 Gap(CCreature* owner, CCreature* other) {
    f32 radius = owner->mRadius;
    return CreatureDistance(owner, other) - radius;
}

static inline f32 Clamp(f32 v, f32 lo, f32 hi) {
    v = v < hi ? v : hi;
    return v > lo ? v : lo;
}

// Unreferenced in this unit; kept as in the original.
static const u32 sEarthquakeUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};

static inline s16 MinS16(s16 a, s16 b) { return a < b ? a : b; }
static inline s16 MaxS16(s16 a, s16 b) { return a > b ? a : b; }

class MotionStateCCFeatEarthquake : public MotionStateCCTechnique {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual s16 GetHitFrame(CCreature* owner, CCreature* target);
};

void MotionStateCCFeatEarthquake::Enter(CCreature* owner) {
    Prepare(owner);
    ApplyTargetsAtHitFrame(owner);
}

void MotionStateCCFeatEarthquake::Update(CCreature* owner) {
    int cur = mPlayer.mCurFrame;
    s16 frame = cur - MotionLength(0x6C, owner->mModelId);
    Camera* camera = &gCamera;
    if (frame >= 0) {
        if (frame < 20) {
            f32 radius = owner->mRadius;
            f32 gap = CreatureDistance(owner, gLocalPlayer) - radius;
            f32 shake = 3.0f + (-1.0f / 15.0f) * (gap - 5.0f);
            shake = shake < 3.0f ? shake : 3.0f;
            shake = shake > 1.0f ? shake : 1.0f;
            camera->mFollow.mShaking = 1;
            camera->mFollow.mShake = (f32)(20 - frame) * (shake / 20.0f);
        } else if (frame == 20) {
            camera->mFollow.mShaking = 0;
        }
    }
    if ((s16)mPlayer.CurFrame() == 0) {
        FloatText* text = &owner->mFloatText;
        text->ShowParamColored(gMsgEarthquake, gFloatTextColor);
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCFeatEarthquake::Exit(CCreature* owner) {
    gCamera.mFollow.mShaking = 0;
    MotionStateCCMES::Exit(owner);
}

s16 MotionStateCCFeatEarthquake::GetHitFrame(CCreature* owner, CCreature* target) {
    s16 delay = (Gap(owner, target) - 5.0f) * (1.0f / 3.0f);
    delay = MaxS16(MinS16(delay, 10), 0);
    delay += MotionLength(0x6C, owner->mModelId);
    return delay;
}

int MotionStateCCFeatEarthquake::GetId() {
    return 0x52;
}
