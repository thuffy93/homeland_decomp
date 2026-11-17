// The wide "rockstone" feats (alone and client): techniques 0x8C and 0x8D
// drop rocks on every target (each with its own effect and name message).
#include "game/StateCC.h"
#include "game/Effect.h"

extern "C" const char* const gMsgRockstone8C; // placeholder names
extern "C" const char* const gMsgRockstone8D;

static const EffectSpec sRockSpec = {0, 0, 0, 1.0f, 1, 2, 0, 0, 1, 0};

class MotionStateCCFeatRockstoneWidely : public MotionStateCCTechnique {
public:
    MotionStateCCFeatRockstoneWidely(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual int GetId();
};

MotionStateCCFeatRockstoneWidely::MotionStateCCFeatRockstoneWidely(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {}

void MotionStateCCFeatRockstoneWidely::Update(CCreature* owner) {
    const char* message = 0;
    switch (mTechnique) {
    case 0x8C:
        message = gMsgRockstone8C;
        break;
    case 0x8D:
        message = gMsgRockstone8D;
        break;
    }
    if ((s16)mPlayer.CurFrame() == 0 && message) {
        FloatText* text = &owner->mFloatText;
        text->ShowParamColored(message, gFloatTextColor);
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCFeatRockstoneWidely::Enter(CCreature* owner) {
    Prepare(owner);
    EffectSpec spec = sRockSpec;
    switch (mTechnique) {
    case 0x8C:
        spec.mId = 0x73D;
        spec.unkC = 1;
        spec.unkD = 2;
        spec.unkE = 0;
        spec.unk4 = mPlayer.GetFrame() - 16;
        break;
    case 0x8D:
        spec.mId = 0x167E;
        spec.unkC = 0;
        spec.unkD = 2;
        spec.unkE = 0;
        spec.unk4 = mPlayer.GetFrame() - 16;
        break;
    }
    int frame = mPlayer.GetFrame();
    spec.unk4 = frame - 16;
    for (u32 i = 0; i < mTargets.mCount; i++) {
        ActionTarget& t = mTargets[i];
        CCreature* target = FindCreature(t.mId);
        DropIfDead(new (4) EffectCCr(&spec, target));
        mTargets[i].Apply(target, frame, &mParam);
    }
}

int MotionStateCCFeatRockstoneWidely::GetId() {
    return 0x4D;
}
