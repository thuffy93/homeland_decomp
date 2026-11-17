// The "earthquake" feat (alone and client): shakes the camera for 20 frames
// after the stomp, harder the closer the local player is; targets are hit
// later the further away they are.
// NONMATCHING: Update (99.5%): float regswap (f2/f3) around the clamp.
#include "game/StateCC.h"

int MotionLength(int motion, u16 kind);               // fn_3_5B094 (placeholder)
f32 CreatureDistance(CCreature* from, CCreature* to); // fn_3_86054 (placeholder)
extern "C" const char* const gMsgEarthquake;          // placeholder names

// The game camera; alone's has 0x44 bytes less before the shake fields.
struct Camera {
#ifdef MODULE_ALONE
    /* 0x000 */ u8 unk0[0x19C];
#else
    /* 0x000 */ u8 unk0[0x1E0];
#endif
    u8 mShaking;
    f32 mShake;
};
extern Camera gCamera;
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

class MotionStateCCFeatEarthquake : public MotionStateCCTechnique {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();
    virtual int GetHitFrame(CCreature* owner, CCreature* target);
};

void MotionStateCCFeatEarthquake::Enter(CCreature* owner) {
    Prepare(owner);
    ApplyTargetsAtHitFrame(owner);
}

void MotionStateCCFeatEarthquake::Update(CCreature* owner) {
    int cur = mPlayer.mCurFrame;
    s16 frame = cur - MotionLength(0x6C, owner->unk2);
    Camera* camera = &gCamera;
    if (frame >= 0) {
        if (frame < 20) {
            f32 shake = 3.0f + (-1.0f / 15.0f) * (Gap(owner, gLocalPlayer) - 5.0f);
            shake = shake < 3.0f ? shake : 3.0f;
            shake = shake > 1.0f ? shake : 1.0f;
            camera->mShaking = 1;
            camera->mShake = (f32)(20 - frame) * (shake / 20.0f);
        } else if (frame == 20) {
            camera->mShaking = 0;
        }
    }
    if ((s16)mPlayer.CurFrame() == 0) {
        FloatText* text = &owner->mFloatText;
        text->ShowParamColored(gMsgEarthquake, gFloatTextColor);
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCFeatEarthquake::Exit(CCreature* owner) {
    gCamera.mShaking = 0;
    MotionStateCCMES::Exit(owner);
}

int MotionStateCCFeatEarthquake::GetHitFrame(CCreature* owner, CCreature* target) {
    int delay = (int)((Gap(owner, target) - 5.0f) * (1.0f / 3.0f));
    delay = (s16)delay < 10 ? delay : 10;
    delay = (s16)delay > 0 ? delay : 0;
    delay += MotionLength(0x6C, owner->unk2);
    return delay;
}

int MotionStateCCFeatEarthquake::GetId() {
    return 0x52;
}
