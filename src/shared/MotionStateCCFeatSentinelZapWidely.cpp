// The sentinel's wide zap (alone and client): targets are hit in order of
// their angle from the sentinel (a sweep), with an effect and sounds; when
// the local player is an ally the camera is pulled back to watch.
#include "game/StateCC.h"
#include "game/Camera.h"
#include "game/Effect.h"

extern "C" void fn_80029A78(int sound, int volume, int pan, int a, int b, int c); // play a sound
extern CCreature* gLocalPlayer;

// Unreferenced in this unit; kept as in the original.
static const u32 sSentinelZapUnk[6] = {0, 0, 6, 0, 0xEBEBEBE6, 0x10101010};
static const EffectSpec sZapSpec = {0x67F, 0, 0, 1.0f, 0, 1, 2, 0, 0, 0};

class MotionStateCCFeatSentinelZapWidely : public MotionStateCCTechnique {
public:
    MotionStateCCFeatSentinelZapWidely(int technique, const ActionTargetList* targets);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x3F4 */ s8 mCameraMoved;
};

MotionStateCCFeatSentinelZapWidely::MotionStateCCFeatSentinelZapWidely(int technique,
                                                                       const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    mCameraMoved = 0;
}

// The camera pull-back shared by the sentinel feats.
static inline void PullBackCamera() {
    CameraFollow* follow = &gCamera.mFollow;
    follow->SetDistance(250.0f, 9, -1);
    follow->SetPitch(-40.0f, 9, -1);
    Vec3 offset(0.0f, 5.0f, -10.0f);
    follow->MoveTo(&offset, 9, -1);
}

void MotionStateCCFeatSentinelZapWidely::Enter(CCreature* owner) {
    EffectPtr<EffectCCr> zap;
    Prepare(owner);
    for (u32 i = 0; i < mTargets.mCount; i++) {
        ActionTarget& t = mTargets[i];
        f32 angle;
        AngleBetween(&angle, owner, FindCreature(t.mId));
        f32 a = angle;
        if (angle >= 3.1415927f) {
            a = angle - 6.2831855f;
        }
        int frame = (int)(117.0f + 17.0f * ((a - -1.0471976f) / 2.0943952f));
        mTargets[i].Apply(owner, frame, &mParam);
    }
    EffectSpec spec = sZapSpec;
    zap.Set(new (4) EffectCCr(&spec, owner));
    if (zap.mEffect) {
        zap.mEffect->mFollow = 1;
    }
    fn_80029A78(0x1EB, 100, 0x40, 0, 0, 0);
    fn_80029A78(0x1E8, 100, 0x40, 0x72, 0, 0);
    if (owner->IsAlly(gLocalPlayer)) {
        PullBackCamera();
        mCameraMoved = 1;
    }
}

void MotionStateCCFeatSentinelZapWidely::Exit(CCreature* owner) {
    if (mCameraMoved) {
        gCamera.mFollow.Reset();
    }
    MotionStateCCMES::Exit(owner);
}

int MotionStateCCFeatSentinelZapWidely::GetId() {
    return 0x4A;
}
