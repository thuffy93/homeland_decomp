// The "meditate" feat (alone and client): holds a pose once the motion has
// played, and renews a meditation aura every 52 frames.
#include "game/StateCC.h"
#include "game/Effect.h"

class MotionStateCCFeatMeditate : public MotionStateCCTechnique {
public:
    MotionStateCCFeatMeditate(int technique, const ActionTargetList* targets);
    virtual void Update(CCreature* owner);
    virtual void Enter(CCreature* owner);
    virtual void Exit(CCreature* owner);
    virtual int GetId();

    /* 0x3F4 */ s16 mAuraTimer;
};

MotionStateCCFeatMeditate::MotionStateCCFeatMeditate(int technique, const ActionTargetList* targets)
    : MotionStateCCTechnique(technique, targets) {
    mAuraTimer = 0;
}

void MotionStateCCFeatMeditate::Update(CCreature* owner) {
    s16 frame = mPlayer.CurFrame();
    if (frame == (s16)mPlayer.GetEndFrame() + 1) {
        owner->mModel->SetPose(1);
    }
    mAuraTimer--;
    if (mAuraTimer <= 0) {
        EffectPtr<EffectCCrMeditate> aura;
        aura.Set(new (4) EffectCCrMeditate(owner));
        mAuraTimer = 0x34;
    }
    MotionStateCCMES::Update(owner);
}

void MotionStateCCFeatMeditate::Enter(CCreature* owner) {
    MotionStateCCTechnique::Enter(owner);
}

void MotionStateCCFeatMeditate::Exit(CCreature* owner) {
    MotionStateCCMES::Exit(owner);
    owner->StopMotionEffect();
}

int MotionStateCCFeatMeditate::GetId() {
    return 0x39;
}
