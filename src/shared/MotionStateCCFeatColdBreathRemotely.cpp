// The remote "cold breath" feat (alone and client): an ice bolt to the
// single target, with a sound on the motion's message frame.
// GetHitFrame: as MotionStateCCSpellFire's (GetFrame seen as returning s16).
#include "game/StateCC.h"
#include "game/Effect.h"

extern "C" void fn_80029A78(int sound, int volume, int pan, int a, int b, int c); // play a sound

static const EffectScale sIceScale = {1.0f, 1.0f, 1.0f};
static const EffectSpec sIceSpec = {0x620, 0, -1, 1.0f, 9, 1, 1, 0, 1, 0};

class MotionStateCCFeatColdBreathRemotely : public MotionStateCCTechnique {
public:
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
    virtual int GetHitFrame(CCreature* owner, CCreature* target);
};

void MotionStateCCFeatColdBreathRemotely::Enter(CCreature* owner) {
    if (mTargets.mCount != 1) {
        HANG();
    }
    Prepare(owner);
    CCreature* target = FindCreature(mTargets[0].GetId());
    EffectScale scale = sIceScale;
    EffectSpec spec = sIceSpec;
    spec.unk4 = mPlayer.GetFrame();
    spec.mVariant = 0;
    EffectPtr<EffectCCrIceShot> ice;
    ice.Set(new (4) EffectCCrIceShot(&spec, owner, target, &scale));
    int frame = GetHitFrame(owner, target);
    mTargets[0].Apply(owner, frame, &mParam);
}

int MotionStateCCFeatColdBreathRemotely::GetHitFrame(CCreature* owner, CCreature* target) {
    int t;
    int travel = EffectCCrIceShot::TravelFrames(owner, target);
    // GetFrame seen as returning s16, called directly (an inline wrapper adds a temp).
    int frame = GetFrame__12MotionPlayerFv(&mPlayer);
    t = travel + 6;
    t = (s16)frame + t;
    return (s16)t;
}

void MotionStateCCFeatColdBreathRemotely::Update(CCreature* owner) {
    s16 frame = mPlayer.CurFrame();
    if (frame == (s16)mPlayer.GetFrame()) {
        fn_80029A78(0x87, 100, 0x40, 0, 0, 0);
    }
    MotionStateCCMES::Update(owner);
}

int MotionStateCCFeatColdBreathRemotely::GetId() {
    return 0x44;
}
