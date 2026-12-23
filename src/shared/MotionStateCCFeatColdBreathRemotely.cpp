// The remote "cold breath" feat (alone and client): an ice bolt to the
// single target, with a sound on the motion's message frame.
// GetHitFrame: as MotionStateCCSpellFire's (the sum is unsigned).
#include "game/StateCC.h"
#include "game/Effect.h"

extern "C" void fn_80029A78(int sound, int volume, int pan, int a, int b, int c); // play a sound

static const EffectScale sIceScale = {1.0f, 1.0f, 1.0f};
static const EffectSpec sIceSpec = {0x620, 0, -1, 1.0f, 9, 1, 1, 0, 0, 1};

class MotionStateCCFeatColdBreathRemotely : public MotionStateCCTechnique {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual s16 GetHitFrame(CCreature* owner, CCreature* target);
};

void MotionStateCCFeatColdBreathRemotely::Enter(CCreature* owner) {
    if (mTargets.mCount != 1) {
        HANG();
    }
    Prepare(owner);
    CCreature* target = FindCreature(mTargets[0].GetId());
    EffectScale scale = sIceScale;
    EffectSpec spec = sIceSpec;
    spec.mStart = mPlayer.GetFrame();
    spec.mVariant = 0;
    EffectPtr<EffectCCrIceShot> ice;
    ice.Set(new (4) EffectCCrIceShot(&spec, owner, target, &scale));
    s16 frame = GetHitFrame(owner, target);
    mTargets[0].Apply(owner, frame, &mParam);
}

s16 MotionStateCCFeatColdBreathRemotely::GetHitFrame(CCreature* owner, CCreature* target) {
    u32 travel = EffectCCrIceShot::TravelFrames(owner, target);
    s16 frame = mPlayer.GetFrame();
    frame = frame + travel + 6;
    return frame;
}

void MotionStateCCFeatColdBreathRemotely::Update(CCreature* owner) {
    s16 frame = mPlayer.CurFrame();
    if (frame == mPlayer.GetFrame()) {
        fn_80029A78(0x87, 100, 0x40, 0, 0, 0);
    }
    MotionStateCCMES::Update(owner);
}

int MotionStateCCFeatColdBreathRemotely::GetId() {
    return 0x44;
}
